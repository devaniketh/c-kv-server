all:
	gcc server.c storage.c -o kv

run:
	./kv
