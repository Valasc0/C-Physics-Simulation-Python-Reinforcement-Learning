import socket
from goal_manager import goalManager
from agent import SACAgent


server = socket.socket(socket.AF_INET,socket.SOCK_STREAM)
agent = SACAgent()
server.bind(("127.0.0.1",5000))
goal = goalManager()


print("1 - Bind successful")

server.listen()
print("Server listening on port 5000")

client_socket ,client_adress = server.accept()

reader = client_socket.makefile("r",encoding="utf-8")

print("Cpp client connected")

while True:

    data = reader.readline() # Get current status of bones
    
    # Split data 
    splitData = data.split()
    
    if not data:
        break

    
    # Remove STATE   
    if splitData[0] == "STATE":    
        splitData.pop(0)

    splitData = list(map(float,splitData))

    states=[]
    for i in range(0,40,4):
        states.extend(splitData[i+1:i+4])

    
    # Send data to nn
    actions = agent.actionDecide(states)
    
    
    # Get action parameteresfrom nn
    message = "ACTION " + " ".join(map(str, actions)) + "\n"
    client_socket.sendall(message.encode("utf-8")) # Send action to aicontroller 
    

reader.close()
client_socket.close()
server.close()