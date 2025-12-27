import socket
import time
from datetime import datetime

UDP_IP = "192.168.20.239"  # Broadcast in your network
UDP_PORT = 4210

sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
sock.setsockopt(socket.SOL_SOCKET, socket.SO_BROADCAST, 1)

while True:
    now = datetime.now().strftime("%H:%M:%S")
    sock.sendto(now.encode(), (UDP_IP, UDP_PORT))
    print("Sent:", now)
    time.sleep(1)
