# Redes de Computadora (SCD1021)

Proyecto final de la experiencia educativa **Redes de Computadora**, en la
que se estudian los fundamentos de las comunicaciones de datos y las
arquitecturas de red.  Este repositorio contiene una implementación en C
de un servidor TCP y su cliente, utilizando la API de sockets de BSD para
la creación de aplicaciones de red sencillas.

## Contenido

* [`server.c`](server.c) – Servidor TCP que escucha en un puerto y acepta una
  conexión entrante.  Lee mensajes del cliente y envía de vuelta un eco de
  los mismos.  Incluye instrucciones para enlazar, escuchar y aceptar
  conexiones.
* [`client.c`](client.c) – Cliente TCP que se conecta al servidor y permite
  escribir mensajes desde la entrada estándar.  Envía cada mensaje al
  servidor y muestra la respuesta recibida.

Para simplificar el ejemplo se gestiona una sola conexión a la vez, pero el
servidor puede adaptarse para manejar múltiples clientes usando `fork` o
hilos (`pthread`).

## Compilación y ejecución

Se necesita un compilador de C como `gcc`.  Para compilar ambos programas:

```bash
gcc server.c -o server
gcc client.c -o client
```

Primero ejecuta el servidor en una terminal:

```bash
./server
```

Luego, en otra terminal, ejecuta el cliente:

```bash
./client
```

Puedes escribir mensajes en el cliente; el servidor los mostrará y devolverá
un eco que el cliente imprimirá.  Este ejercicio pone en práctica el uso
de la pila TCP/IP y la API de sockets, temas centrales del curso.
