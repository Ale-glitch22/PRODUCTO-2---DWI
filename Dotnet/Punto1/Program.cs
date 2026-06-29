using System;
using System.Net.Http;
using System.Text;
using System.Threading.Tasks;
using System.Xml.Linq;

class Program
{
    static async Task Main()
    {
        int valornum = 434566;
        string url = "https://www.dataaccess.com/webservicesserver/NumberConversion.wso";

        string xmlPayload = $@"<soap:Envelope xmlns:soap=""http://schemas.xmlsoap.org/soap/envelope/"">
            <soap:Body>
                <NumberToWords xmlns=""http://www.dataaccess.com/webservicesserver/"">
                    <ubiNum>{valornum}</ubiNum>
                </NumberToWords>
            </soap:Body>
        </soap:Envelope>";

        using (HttpClient client = new HttpClient())
        {
            var content = new StringContent(xmlPayload, Encoding.UTF8, "text/xml");
            var response = await client.PostAsync(url, content);
            string responseString = await response.Content.ReadAsStringAsync();

            // Usamos LINQ to XML para extraer el valor de forma limpia
            XDocument doc = XDocument.Parse(responseString);
            XNamespace ns = "http://www.dataaccess.com/webservicesserver/";
            string result = doc.Descendants(ns + "NumberToWordsResult").FirstOrDefault()?.Value ?? "Error";

            Console.WriteLine($"Número original: {valornum}");
            Console.WriteLine($"Resultado en inglés: {result}");
        }
    }
}