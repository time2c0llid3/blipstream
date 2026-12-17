#include "wire.h"

Wire::Wire(std::string_view port)
: m_port { port }
{
	struct addrinfo hints{};		
	struct addrinfo* res{};		
	int status{};	
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_flags = AI_PASSIVE;	
	
	status = getaddrinfo(nullptr, m_port.c_str(), &hints, &res);
	if (status != 0)
	{
		std::cerr << "ERROR::GAI::" << gai_strerror(status);
		exit(1);
	}
	
	m_socket = socket(res->ai_family, res->ai_socktype, res->ai_protocol);	
	if (m_socket == -1)
	{
		std::cerr << "ERROR::SOCKET::COULD_NOT_CREATE_SOCKET";
		exit(1);
	}

	if(bind(m_socket, res->ai_addr, res->ai_addrlen) == -1)
	{
		std::cerr << "ERROR::BIND::COULD_NOT_BIND_SOCKET";
		exit(1);
	}
	int yes { 1 };
	setsockopt(m_socket, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));	
	if (listen(m_socket, 1) == -1)
	{
		std::cerr << "ERROR::LISTEN::COULD_NOT_LISTEN";
		exit(1);
	}
	struct sockaddr_storage their_addr{};
	socklen_t addr_size { sizeof(their_addr) };
	m_msg_socket = accept(m_socket, (struct sockaddr *)&their_addr, &addr_size);
}

int Wire::send_data()
{
	const char* msg = "Beej was here!";
	int len, bytes_sent;

	len = strlen(msg);
	bytes_sent = send(m_msg_socket, msg, len, 0);
	return bytes_sent;
}
