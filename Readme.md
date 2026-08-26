# Stupid VPN

A tiny, intentionally simple VPN that creates a virtual IP network between machines.

Stupid VPN is designed to behave almost like a network switch, but at Layer 3 (IP) using a TUN interface rather than Layer 2 (Ethernet) using TAP. Any client that can reach the VPN server can join the virtual network without authentication or configuration on the server.

**In short**: connect to the server, create a tun0 interface, assign it an IP, and you're on the virtual network.

# ⚠️ Warning

Stupid VPN provides absolutely no security.

There is:

- No encryption
- No authentication
- No authorization
- No protection against packet interception or modification
- No client isolation

Anyone who can connect to the VPN server can potentially participate in the virtual network.

Do not expose this VPN to an untrusted network or the public Internet unless you understand and accept these risks.

The goal of this project is simplicity and experimentation, not security.

# How It Works

Stupid VPN uses Linux TUN interfaces, which operate at Layer 3.

Instead of forwarding Ethernet frames like a traditional TAP-based VPN or network bridge, the VPN forwards IP packets between connected clients.

Conceptually:

```
             VPN Server
                 |
        +--------+--------+
        |        |        |
      Client   Client   Client
      tun0     tun0     tun0
```


The server primarily acts as a relay. It does not need to be part of the virtual network itself.

If you want the server machine to participate in the VPN network, you can also run Stupid VPN as a client on the server.

# Requirements

Currently, Stupid VPN supports:

- Linux
- TUN support
- gcc
- make (optional)

The project has currently been tested on Ubuntu.

# Building
Using Make

The easiest way to build the VPN is:

```bash
make vpn
```

Using GCC

You can also compile it directly:

```bash
gcc --static -o vpn vpn.c includes/*
```


After building, the executable should be available as:

```bash
./vpn
```

# Running

Stupid VPN has two modes:

Server — accepts clients and relays packets between them.
Client — connects to a server and creates a TUN interface.
Starting the Server

Start the server by specifying the port it should listen on:

```bash
./vpn --server 8090
```


For example, to run it in the background:

```bash
./vpn --server 8090 &
disown
```


The server must be reachable by every client that wants to join the network.

The server is primarily a relay. It does not automatically become part of the VPN network.

Starting a Client

On each client machine, connect to the server by providing its IP address and port:

```bash
./vpn 10.0.0.1 8090
```


Replace 10.0.0.1 with the address of your VPN server.

Once connected, the program creates a TUN interface, typically called tun0.

Configuring the TUN Interface

After starting the client, assign an IP address to the TUN interface:

```bash
ip addr add 10.1.0.1 dev tun0
```


Then bring the interface up:

```bash
ip link set tun0 up
```


You can choose the IP addresses and subnet that you want to use for your virtual network, as long as your configuration is consistent and does not conflict with an existing network.

For example:

Server
  |
  +-- Client A: 10.1.0.1
  |
  +-- Client B: 10.1.0.2
  |
  +-- Client C: 10.1.0.3


After configuring the interfaces, the clients can communicate through the VPN.

Example

Suppose the VPN server is reachable at:

10.0.0.1:8090


Start the server:

```bash
./vpn --server 8090
```


On the first client:

```bash
./vpn 10.0.0.1 8090 &
ip addr add 10.1.0.1 dev tun0
ip link set tun0 up
```


On the second client:

```bash
./vpn 10.0.0.1 8090 &
ip addr add 10.1.0.2 dev tun0
ip link set tun0 up
```


The two clients can then communicate using their VPN addresses:

```bash
ping 10.1.0.2
```

# Design Philosophy

Stupid VPN intentionally keeps things simple.

The project is meant to demonstrate how a very small VPN-like network can be built around a TUN interface without implementing the large feature set normally found in production VPN software.

It is not intended to replace established VPN solutions.

If you need encryption, authentication, access control, NAT traversal, key management, or production-grade reliability, use a mature VPN such as WireGuard or OpenVPN instead.

# Limitations

This project is intentionally minimal, so expect limitations.

In particular:

Linux only
No security
No encryption
No authentication
No automatic IP configuration
No automatic routing configuration
No Layer 2/Ethernet support
No production-grade reliability guarantees

You are expected to configure the IP addresses and networking yourself.

# Contributing

Contributions are very welcome!

Feel free to open issues, suggest improvements, submit pull requests, or experiment with the implementation.

The project is intentionally small, so improvements that keep the implementation simple and understandable are especially welcome.