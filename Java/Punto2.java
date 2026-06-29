package Java;

import java.io.*;
import java.net.*;
import java.net.http.*;
import java.time.Duration;

public class Punto2 {
    public static void main(String[] args) {
        try {
            // 1. INPUT: El número que quieres convertir
            int numero = 4322;

            // --- FASE 1: Llamada SOAP (Obtener texto en inglés) ---
            String xml = "<soap:Envelope xmlns:soap=\"http://schemas.xmlsoap.org/soap/envelope/\">" +
                         "<soap:Body><NumberToWords xmlns=\"http://www.dataaccess.com/webservicesserver/\">" +
                         "<ubiNum>" + numero + "</ubiNum></NumberToWords></soap:Body></soap:Envelope>";

            URL urlSoap = new URL("https://www.dataaccess.com/webservicesserver/NumberConversion.wso");
            HttpURLConnection con = (HttpURLConnection) urlSoap.openConnection();
            con.setRequestMethod("POST");
            con.setRequestProperty("Content-Type", "text/xml; charset=utf-8");
            con.setDoOutput(true);
            try (OutputStream os = con.getOutputStream()) { os.write(xml.getBytes()); }

            BufferedReader in = new BufferedReader(new InputStreamReader(con.getInputStream()));
            StringBuilder responseSoap = new StringBuilder();
            String line;
            while ((line = in.readLine()) != null) responseSoap.append(line);
            in.close();

            String textoEnIngles = responseSoap.toString().split("<m:NumberToWordsResult>")[1].split("</m:NumberToWordsResult>")[0];
            System.out.println("Número: " + numero);
            System.out.println("Inglés: " + textoEnIngles);

            // --- FASE 2: Llamada REST (Traducir a español) ---
            String q = URLEncoder.encode(textoEnIngles, "UTF-8");
            String urlTrad = "https://api.mymemory.translated.net/get?q=" + q + "&langpair=en%7Ces";

            HttpClient client = HttpClient.newBuilder().connectTimeout(Duration.ofSeconds(10)).build();
            HttpRequest request = HttpRequest.newBuilder().uri(URI.create(urlTrad)).GET().build();
            HttpResponse<String> responseTrad = client.send(request, HttpResponse.BodyHandlers.ofString());

            String json = responseTrad.body();
            String startKey = "\"translatedText\":\"";
            String endKey = "\",\"match\"";
            
            if (json.contains(startKey)) {
                String traduccion = json.substring(json.indexOf(startKey) + startKey.length(), json.indexOf(endKey));
                System.out.println("Español: " + traduccion);
            }

        } catch (Exception e) {
            System.err.println("Error en el flujo: " + e.getMessage());
        }
    }
}