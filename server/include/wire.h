#ifndef WIRE_H
#define WIRE_H

#include <iostream>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <cstring>
#include <string_view>

class Wire
{
public:
	Wire(std::string_view port);
	int send_data();
	int recv_data();
	void close_connection();
private:
	std::string m_port{};
	int m_socket{};
  	int m_msg_socket{};
};	
#endif
