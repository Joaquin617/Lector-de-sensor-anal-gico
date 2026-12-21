# Lector de sensor analógico — Arduino Uno:

## Descripción
Proyecto integrador que simula un sensor analógico mediante un potenciómetro. Permite configurar el intervalo de muestreo, ajustar un reloj por software, mostrar lecturas en un LCD 16x2 y guardar registros con hora en la EEPROM interna del Arduino Uno.

## Estructura del repositorio

```text
.
├── README.md
├── arduino/
│   └── TP_FINAL/
│       └── TP_FINAL.ino
├── simulacion/
│   └── README.md
└── docs/
    ├── Esquematico.pdf
    └── Smashing Wluff.pdf
```

## Componentes
- Arduino Uno
- Potenciómetro de 100 kΩ para simular el sensor
- Keypad matricial 4x4
- LCD 16x2 y potenciómetro de 10 kΩ para contraste
- EEPROM interna del microcontrolador

## Conexiones según el código
| Componente | Arduino Uno |
| --- | --- |
| Sensor (cursor del potenciómetro) | A5 |
| Keypad filas 1–4 | D13, D12, D11, D10 |
| Keypad columnas 1–4 | A0, A1, A2, A3 |
| LCD RS, EN, D4, D5, D6, D7 | D2, D3, D4, D5, D6, D7 |

Conectar los extremos del potenciómetro del sensor a 5 V y GND. Consultar el esquema para la alimentación y el contraste del LCD. Verificar las conexiones físicas antes de energizar.

[Vista del montaje (PDF)](docs/Esquematico.pdf) · [Esquema eléctrico (PDF)](docs/Smashing%20Wluff.pdf)

## Uso del teclado
| Tecla | Función |
| --- | --- |
| A (pantalla principal) | Ajustar hora, minutos y segundos (HHMMSS) |
| B (pantalla principal) | Configurar intervalo de muestreo |
| C (pantalla principal) | Consultar registros |
| A / B (menú de intervalo) | Elegir milisegundos / segundos |
| A / B (consulta) | Avanzar / retroceder entre registros |
| D | Confirmar entrada de intervalo antes del máximo de dígitos o salir de la consulta |
| 0–9 | Ingresar valores numéricos |

Las teclas * y # no tienen función asignada. El programa solicita configurar la hora y el intervalo al iniciar. El intervalo admite hasta cuatro dígitos y debe ser mayor que cero.

## Ejecución
1. Abrir `arduino/TP_FINAL/TP_FINAL.ino` en Arduino IDE.
2. Instalar la biblioteca **Keypad** desde el gestor de bibliotecas. El programa también utiliza LiquidCrystal y EEPROM.
3. Seleccionar Arduino Uno y el puerto correspondiente.
4. Compilar y cargar el programa. Configurar hora e intervalo desde el teclado.
5. Opcional: abrir el monitor serie a 9600 baudios.

## Simulación
[ Abrir el circuito en Tinkercad ](https://www.tinkercad.com/things/gp2Wo5okxSm-tp-final/editel?returnTo=https%3A%2F%2Fwww.tinkercad.com%2Fdashboard&sharecode=nvgyoNAB5IRJX0DcqMTAu50ImPXSaiqIDZeOiRBxDEI)

## Estado y limitaciones
Se conserva el código original del trabajo. El reloj se basa en `millis()` y no es un RTC. La inicialización borra lógicamente los registros en cada reinicio. La implementación de la EEPROM requiere revisión: el contador de registros está en RAM, la lectura y escritura usan direcciones distintas y la gestión de índices puede sobrescribir datos. No se garantiza la recuperación correcta de registros ni su persistencia tras reiniciar. Los menús bloqueantes también interrumpen el muestreo mientras están abiertos. No se ha verificado la ejecución en hardware.
