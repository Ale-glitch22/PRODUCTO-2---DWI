package main

import (
	"encoding/json"
	"fmt"
	"io"
	"net/http"
	"net/url"
	"strings"
)

type Respuesta struct {
	Numero  int    `json:"numero"`
	Ingles  string `json:"ingles"`
	Espanol string `json:"espanol"`
}

func handler(w http.ResponseWriter, r *http.Request) {
	// Definimos el número directamente aquí en el código
	const numero = 3466

	// Ejecutamos la lógica con ese número fijo
	ingles := obtenerEnIngles(numero)
	espanol := traducirAEspanol(ingles)

	respuesta := Respuesta{
		Numero:  numero,
		Ingles:  ingles,
		Espanol: espanol,
	}

	w.Header().Set("Content-Type", "application/json")
	json.NewEncoder(w).Encode(respuesta)
}

func main() {
	// Cambiamos "/convertir" por "/"
	http.HandleFunc("/", handler)
	fmt.Println("Servidor iniciado en http://localhost:8080")
	http.ListenAndServe(":8080", nil)
}

// --- COPIA ESTAS FUNCIONES A CONTINUACIÓN ---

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
	res := string(body)
	parts := strings.Split(res, "\"")
	if len(parts) > 1 {
		return parts[1]
	}
	return "Error"
}
