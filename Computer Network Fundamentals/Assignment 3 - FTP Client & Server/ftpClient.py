
# Sadam Rashid
# Server program for CSC 138 Assignment 3
# CSC 138 

import socket
import os
import sys


def main():
    if (len(sys.argv) != 3):
        print("Usage: python ftpClient.py <server_ip> <server_port>")
        sys.exit(1)
    
    host = sys.argv[1]
    port = int(sys.argv[2])
    
    print(f"Connecting to FTP server at {host}:{port}...")
    
    client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    client.connect((host, port))
    print("Connected to FTP server.")
    
    os.makedirs("client_files", exist_ok=True)
    
    while True:
        command = input("Enter command (LIST, GET <filename>, QUIT): ").strip()
        
        if command == "LIST":
            client.sendall(command.encode())
            response = client.recv(4096).decode()
            if response.startswith("OK "):
                files_list = response[3:].strip()
                print("Files on server:", files_list)
            else:
                print("Error from server:", response)
        
        elif command.startswith("GET "):
            client.sendall(command.encode())
            response = client.recv(4096).decode()
            if response.startswith("OK "):
                filesize = int(response[3:].strip())
                filename = command[4:].strip()
                filepath = os.path.join("client_files", filename)
                
                with open(filepath, "wb") as f:
                    bytes_received = 0
                    while bytes_received < filesize:
                        chunk = client.recv(min(4096, filesize - bytes_received))
                        if not chunk:
                            break
                        f.write(chunk)
                        bytes_received += len(chunk)
                
                print(f"File '{filename}' downloaded successfully.")
                print(f"Saved to: {filepath}")
            else:
                print("Error from server:", response)
        
        elif command == "QUIT":
            client.sendall(b"QUIT\n")
            print("Closing connection to server.")
            break
        else:
            print("Invalid command. Please enter LIST, GET <filename>, or QUIT.")
    client.close()
    
    
    
if __name__ == "__main__":
    main()