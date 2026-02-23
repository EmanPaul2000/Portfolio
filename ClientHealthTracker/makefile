all: rebuild_all debug release

build_all: 
	gcc -Wall -o tcp_server tcp_server.c -lpthread
	gcc -Wall -o tcp_client tcp_client.c

clean_all:
	-rm tcp_server tcp_client

rebuild_all: clean_all build_all

debug:
	gcc -Wall -o bin/dbg/tcp_server	tcp_server.c -lpthread
	gcc -Wall -o bin/dbg/tcp_client tcp_client.c -D NORMAL

release:
	gcc -Wall -o bin/rel/tcp_server tcp_server.c -lpthread
	gcc -Wall -o bin/rel/tcp_client tcp_client.c -D FULL