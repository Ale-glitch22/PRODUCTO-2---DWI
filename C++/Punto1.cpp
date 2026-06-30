#include <iostream>
#include <windows.h>
#include <wininet.h>
#include <string>

#pragma comment(lib, "wininet.lib")

// AQUÍ defines el número que quieras procesar
const int NUMERO_A_PROCESAR = 67808878;

int main() {
    HINTERNET hInternet = InternetOpen("SOAPClient", INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0);
    HINTERNET hConnect = InternetConnect(hInternet, "www.dataaccess.com", INTERNET_DEFAULT_HTTPS_PORT, NULL, NULL, INTERNET_SERVICE_HTTP, 0, 0);
    HINTERNET hRequest = HttpOpenRequest(hConnect, "POST", "/webservicesserver/NumberConversion.wso", NULL, NULL, NULL, INTERNET_FLAG_SECURE, 0);

    // Creamos el XML dinámicamente con el número definido arriba
    std::string soapXml = "<soap:Envelope xmlns:soap=\"http://schemas.xmlsoap.org/soap/envelope/\">"
                          "<soap:Body><NumberToWords xmlns=\"http://www.dataaccess.com/webservicesserver/\">"
                          "<ubiNum>" + std::to_string(NUMERO_A_PROCESAR) + "</ubiNum>"
                          "</NumberToWords></soap:Body></soap:Envelope>";

    const char* headers = "Content-Type: text/xml; charset=utf-8";
    HttpSendRequest(hRequest, headers, -1, (LPVOID)soapXml.c_str(), soapXml.length());

    std::string response;
    char buffer[1024];
    DWORD bytesRead;
    while (InternetReadFile(hRequest, buffer, sizeof(buffer) - 1, &bytesRead) && bytesRead > 0) {
        buffer[bytesRead] = 0;
        response += buffer;
    }

    // --- FILTRADO PARA OBTENER SOLO EL RESULTADO ---
    std::string tagStart = "<m:NumberToWordsResult>";
    std::string tagEnd = "</m:NumberToWordsResult>";
    
    size_t posStart = response.find(tagStart);
    if (posStart != std::string::npos) {
        posStart += tagStart.length();
        size_t posEnd = response.find(tagEnd, posStart);
        std::string resultado = response.substr(posStart, posEnd - posStart);
        std::cout << "Resultado para " << NUMERO_A_PROCESAR << ": " << resultado << std::endl;
    } else {
        std::cout << "No se pudo extraer el resultado." << std::endl;
    }

    InternetCloseHandle(hRequest);
    InternetCloseHandle(hConnect);
    InternetCloseHandle(hInternet);
    return 0;
}