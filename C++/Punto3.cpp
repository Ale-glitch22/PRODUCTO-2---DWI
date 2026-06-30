#include <iostream>
#include <string>
#include <winsock2.h> 
#include <windows.h>  
#include <wininet.h>
#include <ws2tcpip.h>

// Enlazamos las librerías necesarias de Windows
#pragma comment(lib, "wininet.lib")
#pragma comment(lib, "ws2_32.lib")

const int NUMERO_A_PROCESAR = 57003344;

// Función para codificar URLs
std::string urlEncode(const std::string& str) {
    std::string new_str = "";
    for (size_t i = 0; i < str.length(); i++) {
        unsigned char c = str[i];
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') new_str += c;
        else if (c == ' ') new_str += "+";
        else { char buf[5]; snprintf(buf, sizeof(buf), "%%%02X", c); new_str += buf; }
    }
    return new_str;
}

// Función auxiliar para reemplazar caracteres (como el \u00f3 a ó)
void reemplazarCadena(std::string& str, const std::string& buscar, const std::string& reemplazar) {
    size_t pos = 0;
    while ((pos = str.find(buscar, pos)) != std::string::npos) {
        str.replace(pos, buscar.length(), reemplazar);
        pos += reemplazar.length();
    }
}

// Toda la lógica del Punto 2 encapsulada en una función
std::string procesarNumero(int numero) {
    HINTERNET hInternet = InternetOpen("ServerClient", INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0);
    if (!hInternet) return "Error iniciando WinINet";

    // 1. SOAP
    HINTERNET hConnectSOAP = InternetConnect(hInternet, "www.dataaccess.com", INTERNET_DEFAULT_HTTPS_PORT, NULL, NULL, INTERNET_SERVICE_HTTP, 0, 0);
    HINTERNET hRequestSOAP = HttpOpenRequest(hConnectSOAP, "POST", "/webservicesserver/NumberConversion.wso", NULL, NULL, NULL, INTERNET_FLAG_SECURE, 0);
    std::string soapXml = "<soap:Envelope xmlns:soap=\"http://schemas.xmlsoap.org/soap/envelope/\"><soap:Body><NumberToWords xmlns=\"http://www.dataaccess.com/webservicesserver/\"><ubiNum>" + std::to_string(numero) + "</ubiNum></NumberToWords></soap:Body></soap:Envelope>";
    HttpSendRequest(hRequestSOAP, "Content-Type: text/xml; charset=utf-8", -1, (LPVOID)soapXml.c_str(), soapXml.length());

    std::string resSOAP; char buffer[1024]; DWORD bytesRead;
    while (InternetReadFile(hRequestSOAP, buffer, sizeof(buffer) - 1, &bytesRead) && bytesRead > 0) { buffer[bytesRead] = 0; resSOAP += buffer; }
    InternetCloseHandle(hRequestSOAP); InternetCloseHandle(hConnectSOAP);

    std::string tagS = "<m:NumberToWordsResult>", tagE = "</m:NumberToWordsResult>";
    size_t pS = resSOAP.find(tagS);
    if (pS == std::string::npos) { InternetCloseHandle(hInternet); return "Error en SOAP"; }
    pS += tagS.length();
    std::string textoIngles = resSOAP.substr(pS, resSOAP.find(tagE, pS) - pS);

    // 2. REST
    std::string pathREST = "/get?q=" + urlEncode(textoIngles) + "&langpair=en%7Ces";
    HINTERNET hConnectREST = InternetConnect(hInternet, "api.mymemory.translated.net", INTERNET_DEFAULT_HTTPS_PORT, NULL, NULL, INTERNET_SERVICE_HTTP, 0, 0);
    HINTERNET hRequestREST = HttpOpenRequest(hConnectREST, "GET", pathREST.c_str(), NULL, NULL, NULL, INTERNET_FLAG_SECURE, 0);
    HttpSendRequest(hRequestREST, NULL, 0, NULL, 0);

    std::string resREST;
    while (InternetReadFile(hRequestREST, buffer, sizeof(buffer) - 1, &bytesRead) && bytesRead > 0) { buffer[bytesRead] = 0; resREST += buffer; }
    InternetCloseHandle(hRequestREST); InternetCloseHandle(hConnectREST); InternetCloseHandle(hInternet);

    std::string tagRestS = "\"translatedText\":\"";
    size_t pRS = resREST.find(tagRestS);
    if (pRS == std::string::npos) return "Error en JSON";
    pRS += tagRestS.length();
    std::string traduccion = resREST.substr(pRS, resREST.find("\"", pRS) - pRS);

    // 3. LIMPIEZA DE CARACTERES
    reemplazarCadena(traduccion, "\\u00f3", "ó");
    reemplazarCadena(traduccion, "\\u00e9", "é");
    reemplazarCadena(traduccion, "\\u00ed", "í");
    reemplazarCadena(traduccion, "\\u00fa", "ú");
    reemplazarCadena(traduccion, "\\u00e1", "á");

    return traduccion;
}

int main() {
    // Inicializar Winsock (API de red de Windows)
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) return 1;

    // Crear el Socket del servidor
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(8080); // Puerto 8080

    // Enlazar y escuchar
    bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 3);

    std::cout << "Servidor C++ iniciado en http://localhost:8080" << std::endl;
    std::cout << "Numero configurado: " << NUMERO_A_PROCESAR << std::endl;
    std::cout << "Presiona Ctrl+C para detener el servidor." << std::endl;

    // Bucle infinito para escuchar peticiones web
    while (true) {
        SOCKET clientSocket = accept(serverSocket, NULL, NULL);
        if (clientSocket == INVALID_SOCKET) continue;

        // Leer la petición HTTP del navegador (para limpiar el buffer)
        char recvbuf[1024];
        recv(clientSocket, recvbuf, sizeof(recvbuf), 0);

        // Procesar el número
        std::string resultadoStr = procesarNumero(NUMERO_A_PROCESAR);
        std::string cuerpoRespuesta = "Procesando numero: " + std::to_string(NUMERO_A_PROCESAR) + "\nResultado: " + resultadoStr;

        // Construir la respuesta HTTP 200 OK con soporte UTF-8
        std::string httpResponse = 
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/plain; charset=UTF-8\r\n"
            "Connection: close\r\n\r\n" + 
            cuerpoRespuesta;

        // Enviar respuesta al navegador y cerrar la conexión con este cliente
        send(clientSocket, httpResponse.c_str(), httpResponse.length(), 0);
        closesocket(clientSocket);
    }

    closesocket(serverSocket);
    WSACleanup();
    return 0;
}