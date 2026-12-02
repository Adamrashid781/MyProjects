import socket

host = "google.com"
port = 80

# Create TCP socket
s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

# Set timeout (in seconds)
s.settimeout(2)

try:
    s.connect((host, port))
    print("Connection successful")

except socket.timeout:
    print("Connection timed out")

except socket.error as e:
    print("Socket error:", e)

finally:
    s.close()
