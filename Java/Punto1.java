package Java; // ESTA LÍNEA ES VITAL PARA QUE NO HAYA ERRORES DE CARPETA

import java.io.*;
import java.net.*;

public class Punto1 {
    public static void main(String[] args) {
        try {
            // ¡AQUÍ CAMBIAS EL NÚMERO!
            int numero = 45699; 

            String endpoint = "https://www.dataaccess.com/webservicesserver/NumberConversion.wso";
            
            String xml = "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n" +
                         "<soap:Envelope xmlns:soap=\"http://schemas.xmlsoap.org/soap/envelope/\">\n" +
                         "  <soap:Body>\n" +
                         "    <NumberToWords xmlns=\"http://www.dataaccess.com/webservicesserver/\">\n" +
                         "      <ubiNum>" + numero + "</ubiNum>\n" +
                         "    </NumberToWords>\n" +
                         "  </soap:Body>\n" +
                         "</soap:Envelope>";

            URL url = new URL(endpoint);
            HttpURLConnection conexion = (HttpURLConnection) url.openConnection();
            conexion.setRequestMethod("POST");
            conexion.setDoOutput(true);
            conexion.setRequestProperty("Content-Type", "text/xml; charset=utf-8");

            try (OutputStream os = conexion.getOutputStream()) {
                os.write(xml.getBytes());
            }

            BufferedReader in = new BufferedReader(new InputStreamReader(conexion.getInputStream()));
            String inputLine;
            StringBuilder response = new StringBuilder();
            while ((inputLine = in.readLine()) != null) {
                response.append(inputLine);
            }
            in.close();

            // Extraemos solo el resultado final del XML
            String res = response.toString();
            String resultadoFinal = res.split("<m:NumberToWordsResult>")[1].split("</m:NumberToWordsResult>")[0];
            
            System.out.println("Enviando petición SOAP para el número: " + numero);
            System.out.println("Resultado en inglés: " + resultadoFinal);

        } catch (Exception e) {
            System.out.println("Error de conexión. Revisa tu internet.");
        }
    }
}