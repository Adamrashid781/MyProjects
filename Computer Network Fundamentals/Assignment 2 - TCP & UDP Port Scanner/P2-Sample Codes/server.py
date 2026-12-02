import socket
import threading

# Function to run a TCP server
def tcp_server(port):

    # Create TCP socket
    server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

    # DO NOT allow port reuse (removed SO_REUSEADDR)

    # Bind to all interfaces on given port
    server_socket.bind(("0.0.0.0", port))

    # Listen for incoming connections
    server_socket.listen(5)

    print(f"TCP server started on port {port}")

    while True:
        conn, addr = server_socket.accept()
        print(f"TCP connection received on port {port} from {addr}")

        conn.sendall(f"Hello from TCP port {port}\n".encode())

        conn.close()


# Function to run a UDP server
def udp_server(port):

    # Create UDP socket
    server_socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

    # Bind socket
    server_socket.bind(("0.0.0.0", port))

    print(f"UDP server started on port {port}")

    while True:
        data, addr = server_socket.recvfrom(1024)

        print(f"UDP packet received on port {port} from {addr}")

        response = f"Hello from UDP port {port}".encode()
        server_socket.sendto(response, addr)


def main():

    threads = []

    # Take input from user
    tcp_lower = int(input("Enter TCP lower range: "))
    tcp_upper = int(input("Enter TCP upper range: "))
    udp_lower = int(input("Enter UDP lower range: "))
    udp_upper = int(input("Enter UDP upper range: "))

    # Start TCP servers
    for port in range(tcp_lower, tcp_upper + 1):
        t = threading.Thread(target=tcp_server, args=(port,))
        t.daemon = True
        t.start()
        threads.append(t)

    # Start UDP servers
    for port in range(udp_lower, udp_upper + 1):
        t = threading.Thread(target=udp_server, args=(port,))
        t.daemon = True
        t.start()
        threads.append(t)

    print("All TCP and UDP services started.")

    for t in threads:
        t.join()


if __name__ == "__main__":
    main()