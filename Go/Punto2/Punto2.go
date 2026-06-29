package main

import (
	"fmt"
	"io"
	"net/http"
	"net/url"
	"strings"
)

func main() {
	numero := 450

	ingles := obtenerEnIngles(numero)
	fmt.Printf("Número: %d\nInglés: %s\n", numero, ingles)

	espanol := traducirAEspanol(ingles)
	fmt.Printf("Español: %s\n", espanol)
}

func obtenerEnIngles(n int) string {
	urlSOAP := "https://www.dataaccess.com/webservicesserver/NumberConversion.wso"
	payload := fmt.Sprintf(`<soap:Envelope xmlns:soap="http://schemas.xmlsoap.org/soap/envelope/"><soap:Body><NumberToWords xmlns="http://www.dataaccess.com/webservicesserver/"><ubiNum>%d</ubiNum></NumberToWords></soap:Body></soap:Envelope>`, n)

	resp, _ := http.Post(urlSOAP, "text/xml; charset=utf-8", strings.NewReader(payload))
	defer resp.Body.Close()

	body, _ := io.ReadAll(resp.Body)
	sBody := string(body)

	start := strings.Index(sBody, "<m:NumberToWordsResult>")
	end := strings.Index(sBody, "</m:NumberToWordsResult>")
	return sBody[start+23 : end]
}

func traducirAEspanol(texto string) string {
	baseUrl := "https://translate.googleapis.com/translate_a/single"
	params := url.Values{}
	params.Add("client", "gtx")
	params.Add("sl", "en")
	params.Add("tl", "es")
	params.Add("dt", "t")
	params.Add("q", texto)

	resp, _ := http.Get(baseUrl + "?" + params.Encode())
	defer resp.Body.Close()

	body, _ := io.ReadAll(resp.Body)
	// Extracción simple de la respuesta JSON de Google
	res := string(body)
	parts := strings.Split(res, "\"")
	if len(parts) > 1 {
		return parts[1]
	}
	return "Error en traducción"
}
