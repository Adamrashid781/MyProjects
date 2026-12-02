# client.py
# Name: Adam Rashid
# Course: CSC138 - Computer Network Fundamentals
# Date: May 2026
# Description: TCP chat client. Connects to the chat server and lets the user
#              JOIN with a username, LIST active users, send private messages
#              with MESG, broadcast with BCST, view history with LOG, and QUIT.
#              A background thread prints server messages while the main thread
#              reads user input, so the two streams don't block each other.

import socket       # TCP/IP socket API
import sys          # Command-line arguments and exit
import threading    # Background receive thread
import time         # Brief sleep after QUIT so server response can be printed


def receive_thread(sock):
    """
    Background thread: continuously reads lines from the server and prints them.
    Uses a byte buffer to reassemble lines split across multiple recv() calls.
    Exits cleanly when the server closes the connection.
    """
    buf = b''   # Accumulates partial data between recv() calls
    while True:
        try:
            chunk = sock.recv(4096)
            if not chunk:
                # Server closed the connection
                break
            buf += chunk
            # Print every complete line that has arrived
            while b'\n' in buf:
                line, buf = buf.split(b'\n', 1)
                text = line.decode('ascii', errors='ignore').strip()
                if text:
                    print(text)
        except OSError:
            break   # Socket was closed by the main thread


def main():
    # Validate command-line usage
    if len(sys.argv) != 3:
        print("usage: python3 client.py <hostname> <port>")
        sys.exit(1)

    hostname = sys.argv[1]      # Server hostname or IP address
    try:
        port = int(sys.argv[2]) # Server port number
    except ValueError:
        print("usage: python3 client.py <hostname> <port>")
        sys.exit(1)

    # Create TCP socket and connect to the server
    sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    try:
        sock.connect((hostname, port))
    except OSError as e:
        print(f"Connection error: {e}")
        sys.exit(1)

    # Start the background thread that prints incoming server messages
    recv = threading.Thread(target=receive_thread, args=(sock,), daemon=True)
    recv.start()

    # Prompt user for their first command (expected to be JOIN <username>)
    print("Enter JOIN followed by your username: ", end='', flush=True)

    try:
        while True:
            line = input()          # Blocks until user presses Enter
            stripped = line.strip()
            if not stripped:
                continue            # Ignore blank lines

            # Send the command to the server
            try:
                sock.sendall((stripped + '\n').encode('ascii'))
            except OSError:
                print("Lost connection to server.")
                break

            # After QUIT is sent, give the server time to respond then exit
            if stripped.upper() == 'QUIT':
                time.sleep(0.5)     # Allow receive thread to print server's confirmation
                break

    except (KeyboardInterrupt, EOFError):
        # User pressed Ctrl+C or stdin was closed — send QUIT gracefully
        try:
            sock.sendall(b'QUIT\n')
        except OSError:
            pass
        time.sleep(0.5)

    finally:
        sock.close()    # Causes receive thread to exit on next recv()


if __name__ == '__main__':
    main()
