import socket

HOST = "127.0.0.1"
PORT = 14200

client = socket.socket(socket.AF_INET, socket.SOCK_STREAM) 
client.connect((HOST, PORT))



client.close()


