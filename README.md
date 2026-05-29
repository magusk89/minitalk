*This project has been created as part of the 42 curriculum by alebarbo.*

# Minitalk

## Description
**Minitalk** is a project designed to explore inter-process communication using **UNIX signals**. The objective is to implement a small data exchange program made up of two executables — a **server** and a **client** — that communicate exclusively through the `SIGUSR1` and `SIGUSR2` signals.

The server is launched first and prints its PID. The client then takes that PID and a string as arguments and transmits the string to the server bit by bit, encoding each bit as one of the two signals. Once the full message is received, the server prints it to standard output.

The bonus part adds a **signal acknowledgement** system where the server confirms reception of each character back to the client, and extends the implementation with **Unicode character support**.

## Instructions
**Installation**
* Run `make` on the root folder of the project to compile `server` and `client`.
* Run `make bonus` on the root folder of the project to also compile the bonus versions.

**Execution**
* Start the server first. It will print its PID upon launch:
```
$> ./server
Server PID: 12345
```
* Run the client with the server PID and the message to send:
```
$> ./client 12345 "Hello, World!"
```
* The server will print the received message. Once transmission is complete, the client will print a confirmation and exit:
```
Received server signal. Messaging complete.
```

In case of error (wrong number of arguments or a signal setup failure), the program displays an appropriate error message.

## Algorithm

**Bit-level encoding**

All communication between the two programs is achieved by mapping the binary representation of data onto UNIX signals: `SIGUSR1` encodes a `0` bit and `SIGUSR2` encodes a `1` bit. Both programs register a shared signal handler via `sigaction` that sets a global variable (`g_signal`) whenever a signal arrives, allowing the spin-wait loops to detect incoming signals without sleeping.

**Client — handshake and message transmission**

Before sending the message, the client first transmits its own PID to the server using `ft_pid_sending`. This function iterates over the 32 bits of the PID, sending one signal per bit with a short `usleep(10)` delay between each to avoid overwhelming the server.

Message transmission is then handled by `ft_msg_sending`. The function iterates over each character of the string one bit at a time (least-significant bit first), sending the appropriate signal. After each bit, the client spin-waits until `g_signal` is set, meaning the server has acknowledged receipt of that bit (in the bonus version via `SIGUSR2`). Once the null terminator is fully sent, the client calls `pause()` and waits for the server's end-of-message acknowledgement (`SIGUSR1`), upon which it prints a confirmation and exits.

**Server — PID reception and message decoding**

On startup, the server registers its signal handler and prints its PID. It then enters `ft_server_loop`, where it first reconstructs the client's PID by calling `ft_pid_processing`. This function reads 32 bits from the incoming signal stream, assembling them into a `pid_t` value using a bitmask that doubles on each iteration.

With the client PID known, the server enters `ft_msg_processing` for each character: it sends a `SIGUSR2` acknowledgement to the client, then spin-waits for the next signal, building up a `char` bit by bit. Once all 8 bits of a character are collected, it is printed with `ft_printf`. This repeats until the null terminator is received, at which point the server sends a final `SIGUSR1` to the client to signal completion, prints a newline, and loops back to wait for the next client.

**Signal safety**

All signal handling is done through `sigaction` with a properly configured `sigset_t` that masks both `SIGUSR1` and `SIGUSR2` during handler execution, preventing re-entrant signal delivery. The one global variable per program (`g_signal`) is the only shared state between the main loop and the signal handler, which is the minimal and justified use permitted by the subject.

## Resources
[signal(7) — Linux manual page](https://www.man7.org/linux/man-pages/man7/signal.7.html)  
[sigaction(2) — Linux manual page](https://www.man7.org/linux/man-pages/man2/sigaction.2.html)  
[kill(2) — Linux manual page](https://www.man7.org/linux/man-pages/man2/kill.2.html)  
[getpid(2) — Linux manual page](https://www.man7.org/linux/man-pages/man2/getpid.2.html)  
[Bitwise operations in C — Wikipedia](https://en.wikipedia.org/wiki/Bitwise_operations_in_C)  

**AI Usage**

AI was used to help write this README.
