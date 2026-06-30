#include <iostream>
#include <windows.h>
#include <wininet.h>
#include <string>

#pragma comment(lib, "wininet.lib")

// AQUÍ defines el número que quieras procesar
const int NUMERO_A_PROCESAR = 5676007; 

// Función para codificar espacios para la URL de la API REST
std::string urlEncode(const std::string& str) {
    std::string new_str = "";
    for(size_t i = 0; i < str.length(); i++) {
        unsigned char c = str[i];
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            new_str += c;
        } else if (c == ' ') {
            new_str += "+";
        } else {
            char buf[5];
            snprintf(buf, sizeof(buf), "%%%02X", c);
            new_str += buf;
        }
    }
    return new_str;
}

int main() {
    std::cout << "Procesando numero: " << NUMERO_A_PROCESAR << "...\n" << std::endl;

    // Inicializamos la conexión a internet de Windows
    HINTERNET hInternet = InternetOpen("Cliente_API", INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0);

    // ==========================================
    // PARTE 1: SOAP (Convertir Número a Inglés)
    // ==========================================
    HINTERNET hConnectSOAP = InternetConnect(hInternet, "www.dataaccess.com", INTERNET_DEFAULT_HTTPS_PORT, NULL, NULL, INTERNET_SERVICE_HTTP, 0, 0);
    HINTERNET hRequestSOAP = HttpOpenRequest(hConnectSOAP, "POST", "/webservicesserver/NumberConversion.wso", NULL, NULL, NULL, INTERNET_FLAG_SECURE, 0);

    std::string soapXml = "<soap:Envelope xmlns:soap=\"http://schemas.xmlsoap.org/soap/envelope/\">"
                          "<soap:Body><NumberToWords xmlns=\"http://www.dataaccess.com/webservicesserver/\">"
                          "<ubiNum>" + std::to_string(NUMERO_A_PROCESAR) + "</ubiNum>"
                          "</NumberToWords></soap:Body></soap:Envelope>";

    const char* headersSOAP = "Content-Type: text/xml; charset=utf-8";
    HttpSendRequest(hRequestSOAP, headersSOAP, -1, (LPVOID)soapXml.c_str(), soapXml.length());

    std::string responseSOAP;
    char buffer[1024];
    DWORD bytesRead;
    while (InternetReadFile(hRequestSOAP, buffer, sizeof(buffer) - 1, &bytesRead) && bytesRead > 0) {
        buffer[bytesRead] = 0;
        responseSOAP += buffer;
    }
    InternetCloseHandle(hRequestSOAP);
    InternetCloseHandle(hConnectSOAP);

    // Extraer texto en inglés del XML
    std::string tagStart = "<m:NumberToWordsResult>";
    std::string tagEnd = "</m:NumberToWordsResult>";
    size_t posStart = responseSOAP.find(tagStart);
    std::string textoIngles = "";
    
    if (posStart != std::string::npos) {
        posStart += tagStart.length();
        size_t posEnd = responseSOAP.find(tagEnd, posStart);
        textoIngles = responseSOAP.substr(posStart, posEnd - posStart);
        std::cout << "1. Resultado SOAP (Ingles): " << textoIngles << std::endl;
    } else {
        std::cout << "Error al comunicarse con SOAP." << std::endl;
        InternetCloseHandle(hInternet);
        return 1;
    }

    // ==========================================
    // PARTE 2: REST (Traducir Inglés a Español)
    // ==========================================
    std::string textoCodificado = urlEncode(textoIngles);
    std::string pathREST = "/get?q=" + textoCodificado + "&langpair=en%7Ces";

    HINTERNET hConnectREST = InternetConnect(hInternet, "api.mymemory.translated.net", INTERNET_DEFAULT_HTTPS_PORT, NULL, NULL, INTERNET_SERVICE_HTTP, 0, 0);
    HINTERNET hRequestREST = HttpOpenRequest(hConnectREST, "GET", pathREST.c_str(), NULL, NULL, NULL, INTERNET_FLAG_SECURE, 0);

    HttpSendRequest(hRequestREST, NULL, 0, NULL, 0);

    std::string responseREST;
    while (InternetReadFile(hRequestREST, buffer, sizeof(buffer) - 1, &bytesRead) && bytesRead > 0) {
        buffer[bytesRead] = 0;
        responseREST += buffer;
    }
    InternetCloseHandle(hRequestREST);
    InternetCloseHandle(hConnectREST);

    // Extraer traducción del JSON
    std::string startTagREST = "\"translatedText\":\"";
    size_t posStartREST = responseREST.find(startTagREST);
    
    if (posStartREST != std::string::npos) {
        posStartREST += startTagREST.length();
        size_t posEndREST = responseREST.find("\"", posStartREST);
        std::string traduccion = responseREST.substr(posStartREST, posEndREST - posStartREST);
        
        std::cout << "2. Resultado REST (Espanol): " << traduccion << std::endl;
    } else {
        std::cout << "Error al procesar JSON o no se encontro traduccion." << std::endl;
    }

    InternetCloseHandle(hInternet);
    return 0;
}