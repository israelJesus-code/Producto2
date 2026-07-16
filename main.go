// Versión 3 — Conversión de número a letras en español.
//
// Instalación:
//     go get github.com/user0608/numeroaletras
//
// Ejecución:
//     go run main.go
//
// Prueba:
//     http://localhost:8000/?n=10
//
// Resultado:
//     diez

package main

import (
	"fmt"
	"net/http"
	"strconv"

	"github.com/user0608/numeroaletras"
)

func main() {
	conv := numeroaletras.NewNumeroALetras()

	http.HandleFunc("/", func(w http.ResponseWriter, r *http.Request) {
		nStr := r.URL.Query().Get("n")
		if nStr == "" {
			nStr = "0"
		}

		n, err := strconv.ParseFloat(nStr, 64)
		if err != nil {
			http.Error(w, "Número inválido", http.StatusBadRequest)
			return
		}

		resultado, err := conv.ToWords(n, 0)

		if err != nil {
			http.Error(w, err.Error(), http.StatusInternalServerError)
			return
		}

		w.Header().Set("Content-Type", "text/plain; charset=utf-8")
		fmt.Fprint(w, resultado)
	})

	fmt.Println("Servidor corriendo en http://localhost:8000/")
	if err := http.ListenAndServe(":8000", nil); err != nil {
		fmt.Println(err)
	}
}
