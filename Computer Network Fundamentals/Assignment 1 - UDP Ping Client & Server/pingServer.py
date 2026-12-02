

# Sadam Rashid
# Server program for CSC 138 Assignment 1
# in this file the pingclient.py file will 'ping' this file and send a message that will be displayed on the CLI here
# and this file will send a message back to the pingclient.py file which will then print the output message
# sample usage : python3 pingserver.py 800x
# I am using the professors code as a template


import socket
import sys
import random # needed for the 30% simulated packet loss


# defining the function to create a server along with the port numbers
def create_server(port):
	# creating the file description here
	svr_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

	# Binding the port and the IP address of the host
	
	svr_socket.bind(("0.0.0.0", port))

	# The server starts listening on ports
	svr_socket.listen(1)

	print(f"Server listening on port: {port}")

	# Opening a loop for clients to connect. Clients may leave or connect at any time.
	while True:
		# The client is accepted and returns the socket descriptor as well as the address of the client.
		cli_socket, cli_address = svr_socket.accept()


		# doing required operations for sending and receiving messages
		data = cli_socket.recv(1024)
		if data:
			# random number generator to simulate 30% packet loss
			if random.random() < 0.3:
				print(f"Packet loss - Message dropped.")
			else:
				# this runs only if the socket was not lost
				print(f"Received from {cli_address}: {data.decode()}")
				# sending ECHO response back to the client
				response = f"ECHO-RESPONSE {data.decode().split()[1]}"
				cli_socket.send(response.encode())	
    	
		# close the socket if timeout and continue to the next iteration of the loop 
		# to wait for the next client to connect and send a message
		cli_socket.close()
   # End while loop

# main function to run the server
def main():
	# checking for the correct number of arguments
	if len(sys.argv) != 2:
		print("Usage: python3 pingserver.py <port number>")
		sys.exit(1)

	# getting the port number from the command line arguments
	port = int(sys.argv[1])
	# starting server
	create_server(port)
   

# running the script
if __name__ == "__main__":
	main()







