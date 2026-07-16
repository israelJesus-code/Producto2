// Versión 2 — Cliente SOAP + traducción inglés→español vía Google Translate API.
//
// Ejecución:  go run main.go
// Prueba:     http://localhost:8000/?n=10  =>  "diez"

package main

import (
	"encoding/json"
	"encoding/xml"
	"fmt"
	"io"
	"net/http"
	"net/url"
	"strings"
)

type SOAPEnvelope struct {
	XMLName xml.Name `xml:"Envelope"`
	Body    SOAPBody `xml:"Body"`
}

type SOAPBody struct {
	Response NumberToWordsResponse `xml:"NumberToWordsResponse"`
}

type NumberToWordsResponse struct {
	Result string `xml:"NumberToWordsResult"`
}

func numberToWords(n string) (string, error) {
	soapBody := fmt.Sprintf(`<?xml version="1.0" encoding="utf-8"?>
<soap:Envelope xmlns:soap="http://schemas.xmlsoap.org/soap/envelope/">
  <soap:Body>
    <NumberToWords xmlns="http://www.dataaccess.com/webservicesserver/">
      <ubiNum>%s</ubiNum>
    </NumberToWords>
  </soap:Body>
</soap:Envelope>`, n)

	req, _ := http.NewRequest("POST",
		"https://www.dataaccess.com/webservicesserver/NumberConversion.wso",
		strings.NewReader(soapBody))
	req.Header.Set("Content-Type", "text/xml; charset=utf-8")
	req.Header.Set("SOAPAction", "")

	resp, err := http.DefaultClient.Do(req)
	if err != nil {
		return "", err
	}
	defer resp.Body.Close()

	body, _ := io.ReadAll(resp.Body)
	var env SOAPEnvelope
	xml.Unmarshal(body, &env)
	return strings.TrimSpace(env.Body.Response.Result), nil
}

func traducirAEspanol(texto string) string {
	encoded := url.QueryEscape(strings.TrimSpace(texto))
	apiURL  := fmt.Sprintf("https://translate.googleapis.com/translate_a/single?client=gtx&sl=en&tl=es&dt=t&q=%s", encoded)

	req, _ := http.NewRequest("GET", apiURL, nil)
	req.Header.Set("User-Agent", "Mozilla/5.0")

	resp, err := http.DefaultClient.Do(req)
	if err != nil {
		return texto
	}
	defer resp.Body.Close()

	body, _ := io.ReadAll(resp.Body)
	var raw []interface{}
	if err := json.Unmarshal(body, &raw); err != nil {
		return texto
	}
	if arr1, ok := raw[0].([]interface{}); ok && len(arr1) > 0 {
		if arr2, ok := arr1[0].([]interface{}); ok && len(arr2) > 0 {
			if s, ok := arr2[0].(string); ok {
				return s
			}
		}
	}
	return texto
}

func main() {
	http.HandleFunc("/", func(w http.ResponseWriter, r *http.Request) {
		n := r.URL.Query().Get("n")
		if n == "" {
			n = "0"
		}
		ingles, err := numberToWords(n)
		if err != nil {
			http.Error(w, err.Error(), http.StatusInternalServerError)
			return
		}
		espanol := traducirAEspanol(ingles)
		w.Header().Set("Content-Type", "text/plain; charset=utf-8")
		fmt.Fprint(w, espanol)
	})
	fmt.Println("Servidor en http://localhost:8000/")
	http.ListenAndServe(":8000", nil)
}
