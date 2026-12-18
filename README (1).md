# Carro Robótico por Voz (ESP32 + L298N)

Carro controlado desde el celular o la PC mediante una página web con botones y **comandos de voz en español**. El ESP32 levanta un servidor web, la página reconoce la voz en el navegador y envía órdenes al carro por WiFi.

Proyecto de Electrónica Digital – Universidad Privada del Norte (UPN).

## Características
- Control con botones: adelante, atrás, izquierda, derecha y STOP.
- Control por voz en español (reconocimiento de voz del navegador).
- Control de velocidad con un deslizador (80 a 255).
- Los giros duran 600 ms y luego el carro se detiene solo.
- Si no encuentra tu red WiFi, el ESP32 crea su propia red como respaldo.

## Archivos
| Archivo | Descripción |
|---|---|
| `ESP_R_Movil_With_Voice.ino` | Código principal: motores, WiFi y servidor web. |
| `PG_WEB.h` | Página web de control (HTML, CSS y JavaScript con la voz). |

Los dos archivos deben estar en la **misma carpeta** para compilar en el Arduino IDE.

## Materiales
- ESP32
- Driver de motores L298N
- Motores DC con ruedas y chasis
- Batería o fuente para los motores
- Cables jumper

## Conexiones (ESP32 → L298N)
| Pin ESP32 | Pin L298N | Función |
|---|---|---|
| GPIO 12 | ENA | Velocidad motor A (PWM) |
| GPIO 14 | IN1 | Dirección motor A |
| GPIO 27 | IN2 | Dirección motor A |
| GPIO 26 | IN3 | Dirección motor B |
| GPIO 25 | IN4 | Dirección motor B |
| GPIO 33 | ENB | Velocidad motor B (PWM) |
| GND | GND | Tierra común (ESP32 y L298N) |

## Configuración antes de cargar el código
En `ESP_R_Movil_With_Voice.ino` cambia los datos de tu red WiFi:

```cpp
const char* WIFI_SSID = "TU_RED_WIFI";
const char* WIFI_PASS = "TU_CONTRASEÑA";
```

Si el carro no logra conectarse en 15 segundos, crea su propia red:
- Red: `Carrito_ESP32`
- Contraseña: `12345678`
- Dirección: `http://192.168.4.1`

## Cómo usarlo
1. Abre el `.ino` en el Arduino IDE (con soporte para placas ESP32 instalado).
2. Selecciona tu placa ESP32 y el puerto, y carga el código.
3. Abre el Monitor Serie a **115200** baudios y mira la dirección IP que aparece (`>>> Abre en el celular: http://...`).
4. Conecta el celular o la PC a la misma red WiFi.
5. Abre esa dirección en el navegador y controla el carro.

## 🎤 Activar el micrófono (reconocimiento de voz)

La página del carro usa `http://` y el navegador bloquea el micrófono en sitios que no son seguros. Para permitirlo, activa esta opción **en la PC**:

> ⚠️ Estos enlaces no se abren con un clic. **Cópialos y pégalos en la barra de direcciones** del navegador y presiona **Enter**.

**Si usas Brave**, copia este enlace:

```
brave://flags/#unsafely-treat-insecure-origin-as-secure
```

**Si usas Chrome**, copia este enlace:

```
chrome://flags/#unsafely-treat-insecure-origin-as-secure
```

Luego sigue estos pasos:

1. En el cuadro de texto de la opción escribe la dirección del carro, por ejemplo `http://192.168.4.1` (o la IP que muestre el Monitor Serie).
2. Cambia la opción a **Enabled**.
3. Pulsa **Relaunch** para reiniciar el navegador.
4. Abre la página del carro y acepta el permiso del micrófono.

> Esta configuración se hace solo en el navegador y solo en el equipo donde la hagas. En el celular, el reconocimiento de voz puede no funcionar con `http://`; en ese caso usa la PC o los botones.

## Comandos de voz
| Di | Acción |
|---|---|
| "adelante", "avanza", "frente", "sigue" | Avanzar |
| "atrás", "reversa", "retrocede" | Retroceder |
| "izquierda" | Girar a la izquierda |
| "derecha" | Girar a la derecha |
| "alto", "para", "detente", "stop", "frena" | Detener |
| "rápido", "acelera" | Velocidad máxima (255) |
| "lento", "despacio" | Velocidad baja (120) |

## Comandos HTTP
El carro recibe órdenes en `/cmd`:

```
http://IP_DEL_CARRO/cmd?c=adelante
http://IP_DEL_CARRO/cmd?c=atras
http://IP_DEL_CARRO/cmd?c=izquierda
http://IP_DEL_CARRO/cmd?c=derecha
http://IP_DEL_CARRO/cmd?c=alto
http://IP_DEL_CARRO/cmd?c=vel&v=200
```

## Autor
Franco Jesús Chinguel Mendoza – [@CHINGUEL1A](https://github.com/CHINGUEL1A)
