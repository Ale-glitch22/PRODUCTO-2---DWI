package Java;

import com.sun.net.httpserver.HttpServer;
import java.io.*;
import java.net.*;
import java.net.http.*;
import java.nio.charset.StandardCharsets;
import java.time.Duration;

public class Punto3 {
    // Cambia este número para probar resultados diferentes
    private static final int NUMERO_A_PROCESAR = 2489088; 

    public static void main(String[] args) throws Exception {
        HttpServer server = HttpServer.create(new InetSocketAddress(8080), 0);
        
        server.createContext("/traducir", exchange -> {
            String resultado = "Procesando número: " + NUMERO_A_PROCESAR + 
                               "\nResultado: " + procesarNumero(NUMERO_A_PROCESAR);
            
            byte[] responseBytes = resultado.getBytes(StandardCharsets.UTF_8);
            exchange.getResponseHeaders().set("Content-Type", "text/plain; charset=UTF-8");
            exchange.sendResponseHeaders(200, responseBytes.length);
            
            try (OutputStream os = exchange.getResponseBody()) { 
                os.write(responseBytes); 
            }
        });
        
        server.setExecutor(null);
        server.start();
        System.out.println("Servidor iniciado en http://localhost:8080/traducir");
        System.out.println("Número configurado: " + NUMERO_A_PROCESAR);
    }

    private static String procesarNumero(int n) {
        try {
            // 1. SOAP: Obtener número a letras en inglés
            String xml = "<soap:Envelope xmlns:soap=\"http://schemas.xmlsoap.org/soap/envelope/\">" +
                         "<soap:Body><NumberToWords xmlns=\"http://www.dataaccess.com/webservicesserver/\">" +
                         "<ubiNum>" + n + "</ubiNum></NumberToWords></soap:Body></soap:Envelope>";
            
            URL urlSoap = new URL("https://www.dataaccess.com/webservicesserver/NumberConversion.wso");
            HttpURLConnection con = (HttpURLConnection) urlSoap.openConnection();
            con.setRequestMethod("POST");
            con.setRequestProperty("Content-Type", "text/xml; charset=utf-8");
            con.setDoOutput(true);
            try (OutputStream os = con.getOutputStream()) { os.write(xml.getBytes()); }
            
            BufferedReader in = new BufferedReader(new InputStreamReader(con.getInputStream()));
            StringBuilder res = new StringBuilder();
            String line;
            while ((line = in.readLine()) != null) res.append(line);
            
            String en = res.toString().split("<m:NumberToWordsResult>")[1].split("</m:NumberToWordsResult>")[0];

            // 2. REST: Traducir a español
            String q = URLEncoder.encode(en, "UTF-8");
            String urlTrad = "https://api.mymemory.translated.net/get?q=" + q + "&langpair=en%7Ces";
            
            HttpClient client = HttpClient.newBuilder().connectTimeout(Duration.ofSeconds(10)).build();
            HttpRequest request = HttpRequest.newBuilder().uri(URI.create(urlTrad)).GET().build();
            HttpResponse<String> response = client.send(request, HttpResponse.BodyHandlers.ofString());
            
            String json = response.body();
            String start = "\"translatedText\":\"";
            String traduccion = json.substring(json.indexOf(start) + start.length(), json.indexOf("\",\"match\""));
            
            // 3. LIMPIEZA FINAL:
            // a) Eliminar etiquetas XML/HTML que la API inserta
            traduccion = traduccion.replaceAll("<[^>]*>", "");
            // b) Reemplazar códigos unicode literales (\u00f3) por sus caracteres reales
            traduccion = traduccion.replace("\\u00f3", "ó")
                                   .replace("\\u00e9", "é")
                                   .replace("\\u00ed", "í")
                                   .replace("\\u00fa", "ú")
                                   .replace("\\u00e1", "á");
            
            return traduccion;
            
        } catch (Exception e) {
            return "Error al procesar: " + e.getMessage();
        }
    }
}