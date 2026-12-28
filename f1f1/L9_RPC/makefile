all: square_server.exe square_client.exe

square_server.exe: server_xdr.c square_server.c server_svc.c
	gcc -I/usr/include/tirpc -o square_server.exe square_server.c server_svc.c server_xdr.c -ltirpc

square_client.exe: square_client.c server_clnt.c server_xdr.c
	gcc -I/usr/include/tirpc -o square_client.exe square_client.c server_clnt.c server_xdr.c -ltirpc

server_xdr.c: server.x
	rpcgen -C server.x

clean:
	rm *.exe server_xdr.c server_svc.c server_clnt.c server.h