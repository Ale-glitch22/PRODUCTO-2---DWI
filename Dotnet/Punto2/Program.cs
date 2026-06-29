using System;
using System.Net.Http;
using System.Text;
using System.Text.Json;
using System.Threading.Tasks;
using System.Xml.Linq;

class Program
{
    static async Task Main()
    {
        long valornum = 37;
        using (HttpClient client = new HttpClient())
        {
            // 1. SOAP
            string xmlPayload = $@"<soap:Envelope xmlns:soap=""http://schemas.xmlsoap.org/soap/envelope/""><soap:Body><NumberToWords xmlns=""http://www.dataaccess.com/webservicesserver/""><ubiNum>{valornum}</ubiNum></NumberToWords></soap:Body></soap:Envelope>";
            var soapContent = new StringContent(xmlPayload, Encoding.UTF8, "text/xml");
            var soapResponse = await client.PostAsync("https://www.dataaccess.com/webservicesserver/NumberConversion.wso", soapContent);
            string soapString = await soapResponse.Content.ReadAsStringAsync();

            XDocument doc = XDocument.Parse(soapString);
            XNamespace ns = "http://www.dataaccess.com/webservicesserver/";
            string ingles = doc.Descendants(ns + "NumberToWordsResult").FirstOrDefault()?.Value ?? "Error";
            Console.WriteLine($"Inglés: {ingles}");

            // 2. Traducción
            string urlTrad = $"https://translate.googleapis.com/translate_a/single?client=gtx&sl=en&tl=es&dt=t&q={Uri.EscapeDataString(ingles)}";
            string tradResponse = await client.GetStringAsync(urlTrad);
            
            // La respuesta de Google viene como [[[ "traducción", ... ]]]
            // Parseamos de forma sencilla para extraer el primer elemento
            using (JsonDocument docJson = JsonDocument.Parse(tradResponse))
            {
                string espanol = docJson.RootElement[0][0][0].GetString() ?? "Error";
                Console.WriteLine($"Español: {espanol}");
            }
        }
    }
}