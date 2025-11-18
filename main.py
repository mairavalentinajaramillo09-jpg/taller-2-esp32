"""
Taller 3 - Sistemas Embebidos
Autora: Mayra Valentina Ramirez

Servidor Web en Raspberry Pi Pico W que muestra únicamente
la lectura de un sensor EMG (valor simulado).
"""

import network
import socket
import time
import random


SSID = "SARAY"
PASS = "valentina22"


def conectar_wifi():
    """
    Conecta la Raspberry Pi Pico W a la red WiFi configurada.

    Returns:
        str: Dirección IP asignada al dispositivo.
    """
    wlan = network.WLAN(network.STA_IF)
    wlan.active(True)
    wlan.connect(SSID, PASS)

    while not wlan.isconnected():
        print("Esperando WiFi...")
        time.sleep(1)

    print("✔ Conectado correctamente:", wlan.ifconfig())
    return wlan.ifconfig()[0]


def leer_emg():
    """
    Simula la lectura del sensor EMG.

    Returns:
        int: Valor aleatorio que representa una lectura EMG.
    """
    return random.randint(300, 700)


def generar_html():
    """
    Genera una página HTML que muestra el valor del sensor EMG.

    Returns:
        str: HTML listo para enviar al navegador.
    """
    emg = leer_emg()

    return f"""
    <html>
    <head>
        <meta http-equiv="refresh" content="2">

        <style>
            body {{
                background:#eef;
                font-family:Arial;
                padding:20px;
            }}
            .caja {{
                background:white;
                padding:20px;
                border-radius:12px;
                width:250px;
                box-shadow:0 0 12px rgba(0,0,0,0.2);
            }}
        </style>
    </head>

    <body>
        <h2>Lectura EMG - Pico W</h2>

        <div class="caja">
            <p><b>EMG:</b> {emg}</p>
        </div>

        <p>Actualiza cada 2 segundos...</p>
    </body>
    </html>
    """


def iniciar_servidor(ip):
    """
    Inicia un servidor web simple en el puerto 80.

    Args:
        ip (str): Dirección IP del servidor.
    """
    addr = (ip, 80)
    s = socket.socket()
    s.bind(addr)
    s.listen(1)

    print(f"🌐 Servidor web activo: http://{ip}")

    while True:
        conn, cliente = s.accept()
        print("Nueva conexión de:", cliente)

        conn.recv(1024)  # Se recibe la solicitud, aunque no se use

        html = generar_html()

        # Encabezados HTTP
        conn.send("HTTP/1.1 200 OK\n")
        conn.send("Content-Type: text/html\n")
        conn.send("Connection: close\n\n")

        conn.sendall(html)
        conn.close()


# --- PROGRAMA PRINCIPAL ---
ip = conectar_wifi()
iniciar_servidor(ip)
