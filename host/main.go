package main

import (
	"bufio"
	"fmt"
	"log"
	"time"

	"go.bug.st/serial"
)

func findArduinoPort() (string, error) {
	ports, err := serial.GetPortsList()
	if err != nil {
		return "", err
	}

	if len(ports) == 0 {
		return "", fmt.Errorf("nie znaleziono żadnych portów szeregowych")
	}

	// W prostym scenariuszu zwracamy pierwszy znaleziony port.
	// W bardziej zaawansowanym można filtrować nazwy (np. szukać "USB" w nazwie na Linuxie)
	return ports[0], nil
}

func main() {
	portName, err := findArduinoPort()
	if err != nil {
		log.Fatal(err)
	}

	fmt.Printf("Automatycznie wykryto port: %s\n", portName)

	mode := &serial.Mode{
		BaudRate: 9600,
	}

	port, err := serial.Open(portName, mode)
	if err != nil {
		log.Fatalf("Błąd otwarcia %s: %v", portName, err)
	}
	defer port.Close()

	// Czasami po otwarciu portu Arduino się restartuje (DTR reset).
	// Dajmy mu chwilę na "pobudkę".
	time.Sleep(2 * time.Second)

	scanner := bufio.NewScanner(port)
	for scanner.Scan() {
		fmt.Printf("[%s] Odczyt: %s\n", time.Now().Format("15:04:05"), scanner.Text())
	}
}
