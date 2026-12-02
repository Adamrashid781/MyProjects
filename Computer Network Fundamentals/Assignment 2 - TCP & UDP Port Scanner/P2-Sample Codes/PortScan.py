# portscan.py
# Name: Sadam Rashid
# Course: CSC 138 - Computer Network Fundamentals
# Date: March 2026
# Description: Network port scanner that checks open TCP and UDP ports on a
#              remote host over a specified port range. Identifies services
#              running on open ports using IANA service name lookups.

import socket   # Core socket library for TCP/UDP connections
import sys      # For command-line argument parsing and exit


def get_service_name(port, protocol):
    """
    Attempt to look up the IANA service name for a given port and protocol.
    Returns the service name string, or 'svc name unavail' if not found.

    Args:
        port (int): The port number to look up.
        protocol (str): 'TCP' or 'UDP' (case-insensitive).
    Returns:
        str: Service name or fallback string.
    """
    try:
        # getservbyport expects lowercase protocol string
        return socket.getservbyport(port, protocol.lower())
    except OSError:
        # No service entry found for this port/protocol combo
        return "svc name unavail"


def scan_tcp(hostname, port_low, port_high):
    """
    Scan a range of TCP ports on the target hostname.
    Uses connect_ex() which returns 0 on success (port open) instead of
    raising an exception. Performs a full connection and then closes the
    socket to avoid half-open scans.

    Args:
        hostname (str): Target host name or IP address.
        port_low (int): Lower bound of port range (inclusive).
        port_high (int): Upper bound of port range (inclusive).
    """
    print(f"scanning host={hostname}, protocol=TCP, ports: {port_low} -> {port_high}")

    # Resolve hostname to IP once before the loop
    try:
        target_ip = socket.gethostbyname(hostname)
    except socket.gaierror as e:
        print(f"Error: Could not resolve hostname '{hostname}': {e}")
        sys.exit(1)

    # Iterate over every port in the range
    for port in range(port_low, port_high + 1):

        # Create a fresh TCP socket for each port (INET domain, SOCK_STREAM)
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

        # Set timeout so we don't hang on unresponsive ports (1.5 seconds)
        sock.settimeout(1.5)

        try:
            # connect_ex returns 0 if connection succeeds, non-zero on failure
            result = sock.connect_ex((target_ip, port))

            if result == 0:
                # Port is open — look up its service name
                service = get_service_name(port, "TCP")
                print(f"port {port} open : {service}")

        except socket.timeout:
            # Port did not respond within the timeout window — skip it
            pass

        except socket.error as e:
            # Any other socket-level error — skip gracefully
            pass

        finally:
            # Always close the socket to avoid half-open connections
            sock.close()


def scan_udp(hostname, port_low, port_high):
    """
    Scan a range of UDP ports on the target hostname.
    UDP has no handshake, so we send a small probe message and wait for
    a response. If no response arrives within the timeout, the port is
    considered closed or filtered.

    Args:
        hostname (str): Target host name or IP address.
        port_low (int): Lower bound of port range (inclusive).
        port_high (int): Upper bound of port range (inclusive).
    """
    print(f"scanning host={hostname}, protocol=UDP, ports: {port_low} -> {port_high}")

    # Resolve hostname to IP once before the loop
    try:
        target_ip = socket.gethostbyname(hostname)
    except socket.gaierror as e:
        print(f"Error: Could not resolve hostname '{hostname}': {e}")
        sys.exit(1)

    # Probe message to send to each UDP port
    probe_message = b"ping"

    # Iterate over every port in the range
    for port in range(port_low, port_high + 1):

        # Create a fresh UDP socket for each port (INET domain, SOCK_DGRAM)
        sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

        # Set timeout so we don't wait forever for a UDP response (1.5 seconds)
        sock.settimeout(1.5)

        try:
            # Send probe message to the target port
            sock.sendto(probe_message, (target_ip, port))

            # Wait to receive a response — if we get one, port is open
            data, addr = sock.recvfrom(1024)

            # Got a response — port is open
            service = get_service_name(port, "UDP")
            print(f"port {port} open : {service}")

        except socket.timeout:
            # No response within timeout — port is closed or filtered
            pass

        except socket.error as e:
            # Any other socket error — skip gracefully
            pass

        finally:
            # Always close the socket after each attempt
            sock.close()


def main():
    """
    Entry point for the port scanner.
    Parses command-line arguments and dispatches to the appropriate
    TCP or UDP scanning function.

    Usage: python portscan.py <hostname> <protocol> <portlow> <porthigh>
    """

    # Check that the correct number of arguments was provided
    # sys.argv[0] is the script name, so we expect 5 total elements
    if len(sys.argv) != 5:
        print("Usage: python portscan.py <hostname> <protocol> <portlow> <porthigh>")
        print("  hostname  : target host name or IP address")
        print("  protocol  : TCP or UDP")
        print("  portlow   : lower port bound (inclusive)")
        print("  porthigh  : upper port bound (inclusive)")
        sys.exit(1)

    # Parse command-line arguments
    hostname = sys.argv[1]          # Target host (e.g., localhost or ecscoding2.csus.edu)
    protocol = sys.argv[2].upper()  # Protocol, normalize to uppercase
    port_low = int(sys.argv[3])     # Lower port bound
    port_high = int(sys.argv[4])    # Upper port bound

    # Validate protocol — only TCP and UDP are supported
    if protocol not in ("TCP", "UDP"):
        print(f"Error: protocol must be 'TCP' or 'UDP', got '{protocol}'")
        sys.exit(1)

    # Validate port range — ports must be 0-65535 and low <= high
    if not (0 <= port_low <= 65535) or not (0 <= port_high <= 65535):
        print("Error: port numbers must be between 0 and 65535")
        sys.exit(1)

    if port_low > port_high:
        print("Error: portlow must be less than or equal to porthigh")
        sys.exit(1)

    # Dispatch to the correct scanner based on protocol
    if protocol == "TCP":
        scan_tcp(hostname, port_low, port_high)
    else:
        scan_udp(hostname, port_low, port_high)


# Standard Python entry-point guard
if __name__ == "__main__":
    main()