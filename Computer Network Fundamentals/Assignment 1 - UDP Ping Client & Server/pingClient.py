
# Sadam Rashid
# Client program for CSC 138 Assignment 1
# In this assignment, i will make this client file ping the server file and they will communicate with each other
# The client will get the arguments from the user as python <program name> <Host name> <port number>
# Its usage will be python3 client.py ecs-coding1.csus.edu 800x
# I am using the professors code as a template  on how to write mine



# import libraries
import socket
import sys
import time	# needed to catch RTT


# define the function for creating the client
def create_client(svr_ip, svr_port):
	# we need a list so we can save the RTT values for the 10 ECHO-REQUESTS that we will use for the slowest, fastest and average RTT calculations	
	RTT_values = []
	for i in range(1, 11):
		# defining the socket and describing it here
		# We create the socket and set its parameters
		cli_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

		# socket timeout is set to 1 second, if the server does not respond within 1 second, 
		# we will consider it a packet loss and move on to the next ECHO-REQUEST
		cli_socket.settimeout(1)

		# this is how we connect to the server IP address adn the port information that we just declared in the line above
		cli_socket.connect((svr_ip, svr_port))

		
		# here is how we communicate with the server. (send / recieve )
		# for loop to automate 10 sends
	
		try:
			# starting to count for the RTT
			start = time.perf_counter()

			# Sending ECHO request
			message = f"ECHO-REQUEST {i}"
			cli_socket.send(message.encode())

			# receiving ECHO message
			response = cli_socket.recv(1024)

			# Stopping the stopwatch here
			stop = time.perf_counter()

			# Calculating RTT
			RTT = (stop - start)*1000
			
			if response:
				print(f"Recieved from ('svr_ip', 'svr_port'): ECHO-RESPONSE - RTT: {RTT:.2f} ms")
				# adding the RTT value to the list of RTT values for the 10 ECHO-REQUESTS
				RTT_values.append(RTT)
		
		except socket.timeout:
			print(f"Request timed out for ECHO-REQUEST {i}")
	if RTT_values:
    	# Ping statistics
		print(f"Packets: Sent = 10, Received = {len(RTT_values)}, Lost = {10 - len(RTT_values)} ({(10 - len(RTT_values))/10*100}% loss)")
		# RTT statistics
		print(f"Minimum RTT: {min(RTT_values):.2f} ms,  Maximum RTT: {max(RTT_values):.2f} ms,  Average: {sum(RTT_values)/len(RTT_values):.2f} ms")
	else:
		print("No packets were received, all packets were lost.")

	# closing the socket
	cli_socket.close()



# Defining the main function here:
def main():
	# arguments check, if the number of arguments passed is valid, then we accept it, else reject
	if len(sys.argv) != 3:
		print("Usage python3 client.py <server_ip> <server_port>")
		sys.exit(1)

	# seperating the user input of IP and PORT
	svr_ip = sys.argv[1]
	svr_port = int(sys.argv[2])

	# starting the client function
	create_client(svr_ip, svr_port)


# running script
if __name__ == "__main__":
	main()

