#include "../inc/Server.hpp"
#include <iostream>

int	main(int argc, char **argv)
{
	try
	{
		Server server(argc, argv);
		server.start();
		server.stop();
	}
	catch (const std::exception &e)
	{
		std::cerr << "Exception: " << e.what() << std::endl;
		return (1);
	}
	
	return (0);
}
