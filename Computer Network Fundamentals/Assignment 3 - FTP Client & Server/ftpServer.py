


import socket       # needed TCP Networking
import threading    # needed for handling multiple clients
import os           # needed for file handling
import sys          # needed for command line arguments


def handle_client(conn, addr):
    print(f"Handling client {addr}")
    
    # Receive the command from the client
    try:
        while True:
            data = conn.recv(1024)
            if not data:
                break
            
            command = data.decode().strip()
            print(f"Received command from {addr}: {command}")
            
            if command == "LIST":
                # get list of files
                files = os.listdir("server_files")
                files_list = ", ".join(files) + ", "
                response = "OK " + files_list + "\n"
                conn.sendall(response.encode())
                pass
            
            elif command.startswith("GET "):
                # get the filename and send the file contents
                filename = command[4:].strip()
                filepath = os.path.join("server_files", filename)
                
                # checking if the file exists
                if not os.path.isfile(filepath):
                    conn.sendall(b"ERROR File not found\n")
                else:
                    filesize = os.path.getsize(filepath)
                    conn.sendall(f"OK {filesize}\n".encode())
                    with open(filepath, "rb") as f:
                        while True:
                            chunk = f.read(4096)
                            if not chunk:
                                break
                            conn.sendall(chunk)
                    print(f"Sent file {filename} to {addr}")
                pass
            
            elif command == "QUIT":
                print(f"Client {addr} requested to quit.")
                break
            else:
                conn.sendall(b"ERROR Unknown command\n")
    except Exception as e:
        print(f"Error handling client {addr}: {e}")
    finally:
        conn.close()


def main():
    # checking for the correct number of arguments
    if len(sys.argv) != 2:
        print("Usage: python3 ftpServer.py <port number>")
        sys.exit(1)

    # getting the port number from the command line arguments
    port = int(sys.argv[1])

    
    server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    server.bind(("0.0.0.0", port))
    server.listen(5)
    print(f"FTP Server listening on port: {port}")
    
    while True:
        conn, addr = server.accept()
        print(f"Connected by {addr}")
        
        # Adding threading to handle multiple clients
        thread = threading.Thread(target=handle_client, args=(conn, addr))
        thread.start()

    # creating the file description here
    svr_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)



if __name__ == "__main__":
    main()
