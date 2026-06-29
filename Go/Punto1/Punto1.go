package main

import (
	"fmt"
	"io"
	"net/http"
	"strings"
)

func main() {
	valornum := 7899443
	url := "https://www.dataaccess.com/webservicesserver/NumberConversion.wso"

	xmlPayload := fmt.Sprintf(`<soap:Envelope xmlns:soap="http://schemas.xmlsoap.org/soap/envelope/"><soap:Body><NumberToWords xmlns="http://www.dataaccess.com/webservicesserver/"><ubiNum>%d</ubiNum></NumberToWords></soap:Body></soap:Envelope>`, valornum)

	resp, err := http.Post(url, "text/xml; charset=utf-8", strings.NewReader(xmlPayload))
	if err != nil {
		fmt.Println("Error en la petición:", err)
		return
	}
	defer resp.Body.Close()

	body, _ := io.ReadAll(resp.Body)
	sBody := string(body)

	// Búsqueda simple de subcadena (más fiable que el Unmarshal aquí)
	start := strings.Index(sBody, "<m:NumberToWordsResult>")
	end := strings.Index(sBody, "</m:NumberToWordsResult>")

	if start != -1 && end != -1 {
		resultado := sBody[start+23 : end]
		fmt.Println("Número original:", valornum)
		fmt.Println("Resultado en inglés:", resultado)
	} else {
		fmt.Println("No se encontró el resultado. Respuesta del servidor:")
		fmt.Println(sBody) // Esto nos mostrará si el servidor devolvió un error
	}
}
