using System.Xml.Linq;

var builder = WebApplication.CreateBuilder(args);
var app = builder.Build();

// --- CONFIGURACIÓN ---
const long VALORNUM = 45;
// ---------------------

app.MapGet("/", async (HttpContext context) =>
{
    using var client = new HttpClient();

    // 1. SOAP
    string xmlPayload = $@"<soap:Envelope xmlns:soap=""http://schemas.xmlsoap.org/soap/envelope/""><soap:Body><NumberToWords xmlns=""http://www.dataaccess.com/webservicesserver/""><ubiNum>{VALORNUM}</ubiNum></NumberToWords></soap:Body></soap:Envelope>";
    var soapContent = new StringContent(xmlPayload, System.Text.Encoding.UTF8, "text/xml");
    var soapResponse = await client.PostAsync("https://www.dataaccess.com/webservicesserver/NumberConversion.wso", soapContent);
    string soapString = await soapResponse.Content.ReadAsStringAsync();

    XNamespace ns = "http://www.dataaccess.com/webservicesserver/";
    string ingles = XDocument.Parse(soapString).Descendants(ns + "NumberToWordsResult").FirstOrDefault()?.Value ?? "Error";

    // 2. Traducción
    string urlTrad = $"https://translate.googleapis.com/translate_a/single?client=gtx&sl=en&tl=es&dt=t&q={Uri.EscapeDataString(ingles)}";
    string tradResponse = await client.GetStringAsync(urlTrad);
    string espanol = System.Text.Json.JsonDocument.Parse(tradResponse).RootElement[0][0][0].GetString() ?? "Error";

    // 3. Respuesta HTML
    context.Response.ContentType = "text/html; charset=utf-8";
    await context.Response.WriteAsync($"<h1>Resultado</h1><p>El número en letras es: <b>{espanol}</b></p>");
});

app.Run();