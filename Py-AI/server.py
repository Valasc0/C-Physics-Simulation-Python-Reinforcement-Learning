import socket


class TCPServer:

    def __init__(self):

        self.server = socket.socket(
            socket.AF_INET,
            socket.SOCK_STREAM
        )

        self.server.setsockopt(
            socket.SOL_SOCKET,
            socket.SO_REUSEADDR,
            1
        )

        self.server.bind(("127.0.0.1", 5000))
        self.server.listen()

        print("Waiting for C++ connection...")

        self.client_socket, self.client_address = self.server.accept()

        self.reader = self.client_socket.makefile(
            "r",
            encoding="utf-8"
        )

        print("C++ client connected")

    def receiveState(self):

        data = self.reader.readline()

        if not data:
            return None

        splitData = data.split()

        if not splitData or splitData[0] != "STATE":
            return None

        splitData.pop(0)

        values = list(map(float, splitData))

        if len(values) != 40:
            print("Invalid state size:", len(values))
            return None

        states = []

        for i in range(0, 40, 4):
            states.extend(values[i + 1:i + 4])

        return states


    def sendAction(self, actions):

        if len(actions) != 20:
            raise ValueError("Action size must be 20")

        message = "ACTION " + " ".join(map(str, actions)) + "\n"

        self.client_socket.sendall(
            message.encode("utf-8")
        )

    def close(self):

        self.reader.close()
        self.client_socket.close()
        self.server.close()

    def sendReset(self):
        print("RESETTTTTT")
        self.client_socket.sendall(b"RESET\n")

