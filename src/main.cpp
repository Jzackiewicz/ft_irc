#include "../inc/tmp.hpp"
#include <sys/socket.h> 
#include <netinet/in.h>
#include <cstring> 
#include <iostream>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdexcept>
#include <cstdlib>
#include <cstdio>
#include <netdb.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string>

int	main(int argc, char **argv)
{
	try
	{
		if (argc != 3)
		{
			std::cerr << "Usage: " << argv[0] << " <port> <password>" << std::endl;
			return (1);
		}
	}
	catch (const std::exception &e)
	{
		std::cerr << "Exception: " << e.what() << std::endl;
		return (1);
	}

	int lfd = socket(AF_INET6, SOCK_STREAM, 0);
	if (lfd < 0)
		return (1);
	int opt = 1;
    setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
	sockaddr_in6 addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin6_family = AF_INET6;        // IPv6
    addr.sin6_addr = in6addr_any;       // nasłuchuj na wszystkich interfejsach
    addr.sin6_port = htons(std::atoi(argv[1]));       // port 6667 (IRC)

	// 4. Przypinamy gniazdo do adresu i portu
    if (bind(lfd, (sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return 1;
    }

    // 5. Włączamy nasłuchiwanie
    if (listen(lfd, 5) < 0) { // 5 = ile połączeń może czekać w kolejce
        perror("listen");
        return 1;
    }

    std::cout << "Serwer nasłuchuje na porcie 6667...\n";

	// 6. Czekamy na klienta
    sockaddr_in6 client_addr;
    socklen_t client_len = sizeof(client_addr);
    int cfd = accept(lfd, (sockaddr*)&client_addr, &client_len);
    if (cfd < 0) { perror("accept"); return 1; }
    std::cout << "Połączono z klientem.\n";

    // 7. Rozmowa: odbieramy i wysyłamy dane
    char buf[1024];
    ssize_t n = recv(cfd, buf, sizeof(buf)-1, 0); // odbiór
    if (n > 0)
	{
        buf[n] = '\0'; // zakończenie stringa
        std::cout << "Otrzymano: " << buf << "\n";
        send(cfd, buf, n, 0); // odeślij to samo (echo)
    }

    // 8. Zamykamy połączenia
    close(cfd); // zamykamy klienta
    close(lfd); // zamykamy gniazdo nasłuchujące

	return (0);
}
