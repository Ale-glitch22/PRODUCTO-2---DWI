package Java; 
import java.net.URI;
import java.net.http.HttpClient;
import java.net.http.HttpRequest;
import java.net.http.HttpResponse;

public class conversiondenumeros { 
    
    public static void main(String[] args) {
        String soapEndpointUrl = "https://www.dataaccess.com/webservicesserver/NumberConversion.wso";
        
        // 2. Construir el cuerpo de la petición SOAP en XML (Enviando el número 500)
        String xmlPayload = "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n" +
                "<soap:Envelope xmlns:soap=\"http://schemas.xmlsoap.org/soap/envelope/\">\n" +
                "  <soap:Body>\n" +
                "    <NumberToWords xmlns=\"http://www.dataaccess.com/webservicesserver/\">\n" +
                "      <ubiNum>500</ubiNum>\n" +
                "    </NumberToWords>\n" +
                "  </soap:Body>\n" +
                "</soap:Envelope>";

        try {
         
            HttpClient client = HttpClient.newHttpClient();
            HttpRequest request = HttpRequest.newBuilder()
                    .uri(URI.create(soapEndpointUrl))
                    .header("Content-Type", "text/xml; charset=utf-8")
                    .POST(HttpRequest.BodyPublishers.ofString(xmlPayload))
                    .build();

            HttpResponse<String> response = client.send(request, HttpResponse.BodyHandlers.ofString());
            String responseBody = response.body();
            
            String startTag = "<NumberToWordsResult>";
            String endTag = "</NumberToWordsResult>";
            
            int startIndex = responseBody.indexOf(startTag);
            int endIndex = responseBody.indexOf(endTag);
            
            if (startIndex != -1 && endIndex != -1) {
                String result = responseBody.substring(startIndex + startTag.length(), endIndex);
                System.out.println("Resultado en inglés: " + result.trim());
            } else {
                System.out.println("No se encontró el resultado en la respuesta:\n" + responseBody);
            }
            
        } catch (Exception e) {
            System.err.println("Ocurrió un error al consumir el servicio SOAP:");
            e.printStackTrace();
        }
    }
}