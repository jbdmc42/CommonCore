*This project has been created as part of the 42 curriculum by joaobarb.*

# NETPRACTICE

## Description

- ### Overview

**NetPractice** is a small-scale networking and addressing training project designed to introduce the fundamental concepts of computer networking.

The goal of this project is to solve 10 different networking exercises by configuring IP addresses, subnet masks and routing tables, allowing devices across different networks to communicate correctly.

The main concepts studied throughout this project are:

- TCP/IP addressing
- Valid and Invalid IPs and Subnet Masks
- Network and Broadcast Addresses
- Default Gateways
- Routing Tables
- General functioning of Routers and Switches
- OSI Model and its Layers

- ### TCP/IP

***TCP/IP*** stands for ***Transmission Control Protocol / Internet Protocol***. It is a suite of communication protocols that allows devices to exchange information across interconnected networks.

While IP is responsible for addressing and routing packets, TCP is responsible for ensuring that data is delivered reliably and in the correct order.

#### How TCP works:

TCP establishes a connection between two devices before exchanging data. This process is known as the ***Three-Way Handshake***.

```text
    Client                         Server
       |                              |
       | ----------- SYN -----------> |
       | <-------- SYN-ACK ---------- |
       | ----------- ACK -----------> |
       |                              |
       |    Connection established    |
       |                              |
       | <------ Data Exchange -----> |
```

- **SYN:** The client requests a connection.
- **SYN-ACK:** The server acknowledges the request.
- **ACK:** The client confirms the connection.

Once the connection is established, TCP ensures that:

- Data is delivered in the correct order.
- Lost data is retransmitted.
- Duplicate data is identified.
- Data transmission is controlled to avoid overwhelming the receiver or congesting the network.

TCP is commonly used in applications where reliable data transmission is important, such as websites, emails and file transfers.

- ### Valid and Invalid IPs and Subnet Masks

***IP*** or ***Internet Protocol*** is the set of rules responsible for addressing and routing packets across networks.

An IPv4 address consists of 32 bits divided into four groups of 8 bits, known as ***octets***.

Each octet can have a decimal value between 0 and 255.

IP addresses are divided into two sections:

- The Network Part
- The Host Part

A ***Subnet Mask*** determines where the split between these two sections occurs.

#### How IPs and Subnet Masks work:

- **Parts and Divisions**

```text
    Example:

    IP:     192.168.1.42
    Mask:   255.255.255.0

    Divisions:

    [ Network Part ] [ Host Part ]
    | 192.168.1      | 42        |
```

This means that devices with an IP address beginning with
***192.168.1.XXX*** and using the same subnet mask belong to the same IP subnet.

The remaining part identifies each individual host within that subnet.

This could also be represented as:

```text
    192.168.1.42/24
```

This representation is known as ***CIDR***, or ***Classless Inter-Domain Routing***.

- **But what does /24 mean?**

A subnet mask of:

```text
    255.255.255.0
```

Is represented in binary as:

```text
    11111111.11111111.11111111.00000000
```

The subnet mask contains 24 consecutive bits set to 1, followed by 8 bits set to 0.

```text
    11111111.11111111.11111111.00000000
    |------ Network Bits ----| Host |
              24 bits         8 bits
```

Therefore:

- Bits set to **1** represent the network portion.
- Bits set to **0** represent the host portion.

The number after the slash represents the number of network bits.

#### Common Subnet Masks

| CIDR | Subnet Mask     | Host Bits | Total Addresses | Usable Hosts |
|------|-----------------|-----------|-----------------|--------------|
| /8   | 255.0.0.0       | 24        | 16,777,216      | 16,777,214   |
| /16  | 255.255.0.0     | 16        | 65,536          | 65,534       |
| /24  | 255.255.255.0   | 8         | 256             | 254          |
| /25  | 255.255.255.128 | 7         | 128             | 126          |
| /26  | 255.255.255.192 | 6         | 64              | 62           |
| /27  | 255.255.255.224 | 5         | 32              | 30           |
| /28  | 255.255.255.240 | 4         | 16              | 14           |
| /29  | 255.255.255.248 | 3         | 8               | 6            |
| /30  | 255.255.255.252 | 2         | 4               | 2            |

The total number of addresses within a subnet can be calculated using:

```text
    Total Addresses = 2 ^ (32 - CIDR)
```

For conventional IPv4 subnets up to /30, the number of usable host addresses is:

```text
    Usable Hosts = 2 ^ (32 - CIDR) - 2
```

Two addresses are reserved for the Network Address and the Broadcast Address.

The /31 and /32 prefixes are special cases and do not follow this conventional host calculation.

#### Network and Broadcast Addresses

Every conventional IPv4 subnet contains two reserved addresses:

- **Network Address:** Identifies the network itself.
- **Broadcast Address:** Identifies all hosts within that network.

For example:

```text
    IP:                 192.168.1.42/24
    Subnet Mask:        255.255.255.0

    Network Address:    192.168.1.0
    First Usable IP:     192.168.1.1
    Last Usable IP:      192.168.1.254
    Broadcast Address:  192.168.1.255
```

Neither the Network Address nor the Broadcast Address can normally be assigned to an individual device.

#### Subnetting

Subnetting is the process of dividing a larger network into smaller networks.

For example, a /24 network can be divided into four /26 networks.

```text
    Original Network:

    192.168.1.0/24
    Range: 192.168.1.0 - 192.168.1.255

    Divided Networks:

    192.168.1.0/26
    Range: 192.168.1.0 - 192.168.1.63

    192.168.1.64/26
    Range: 192.168.1.64 - 192.168.1.127

    192.168.1.128/26
    Range: 192.168.1.128 - 192.168.1.191

    192.168.1.192/26
    Range: 192.168.1.192 - 192.168.1.255
```

Each of these networks contains 64 addresses, of which 62 can be assigned to hosts.

#### Calculating Subnet Ranges

A simple way to calculate subnet ranges is to subtract the value of the relevant subnet mask octet from 256.

```text
    Subnet Mask: 255.255.255.192 (/26)

    Block Size = 256 - 192
    Block Size = 64
```

The networks therefore start at multiples of 64 in the last octet.

```text
    0
    64
    128
    192
```

The first address of each range is the Network Address, while the last address is the Broadcast Address.

#### Valid and Invalid IP Addresses

An IPv4 address may be invalid or unsuitable for assignment to a host for several reasons:

| IP Address       | Reason                              |
|------------------|-------------------------------------|
| 192.168.1.256    | An octet cannot exceed 255          |
| 192.168.1.-1     | An octet cannot be negative          |
| 192.168.1.0/24   | Network Address                     |
| 192.168.1.255/24 | Broadcast Address                   |
| 127.0.0.1        | Reserved for loopback communication |
| 0.0.0.0          | Unspecified Address                 |
| 255.255.255.255  | Limited Broadcast Address           |

Two devices within the same network must also not share the same IP address, as this would cause an IP address conflict.

It is important to understand that an address ending in .0 or .255 is not necessarily invalid. Whether an address is a Network or Broadcast Address depends on its subnet mask.

#### Valid and Invalid Subnet Masks

A valid subnet mask must contain consecutive bits set to 1, followed by consecutive bits set to 0.

```text
    Valid:

    255.255.255.192

    11111111.11111111.11111111.11000000

    Invalid:

    255.255.255.160

    11111111.11111111.11111111.10100000
```

Once a bit is set to 0, no subsequent bit can be set to 1.

The possible decimal values of an individual subnet mask octet are:

```text
    255 = 11111111
    254 = 11111110
    252 = 11111100
    248 = 11111000
    240 = 11110000
    224 = 11100000
    192 = 11000000
    128 = 10000000
      0 = 00000000
```

These values must still respect the consecutive-bit rule across the entire subnet mask.

#### Private IP Addresses

Private IP addresses are reserved for internal networks and are not directly routable across the public Internet.

The three main private IPv4 address ranges are:

| Range                           | CIDR           |
|---------------------------------|----------------|
| 10.0.0.0 - 10.255.255.255        | 10.0.0.0/8     |
| 172.16.0.0 - 172.31.255.255      | 172.16.0.0/12  |
| 192.168.0.0 - 192.168.255.255    | 192.168.0.0/16 |

These addresses are commonly used in domestic, corporate and educational networks.

- ### Gateways

A ***Gateway*** is a device that provides access from one network to another.

A ***Default Gateway*** is the device to which packets are sent when their destination is outside the local network and no more specific route is available.

In most conventional networks, the default gateway is an interface belonging to a router.

#### How Gateways work:

```text
    Network A                         Network B
    192.168.1.0/24                    192.168.2.0/24

    Computer A        Router          Computer B
    192.168.1.10      Interface 1     192.168.2.10
          |           192.168.1.1           |
          |                 |               |
          +-----------------+               |
                            |               |
                      Interface 2          |
                      192.168.2.1           |
                            |               |
                            +---------------+
```

Computer A:

```text
    IP:              192.168.1.10
    Mask:            255.255.255.0
    Default Gateway: 192.168.1.1
```

Computer B:

```text
    IP:              192.168.2.10
    Mask:            255.255.255.0
    Default Gateway: 192.168.2.1
```

Since both computers belong to different networks, they cannot communicate directly through their local network.

Instead, Computer A sends the packet to its gateway, which forwards it to Network B.

Computer B can then send a response through its own gateway.

A conventional default gateway must belong to the same subnet as the device using it.

#### Routing Tables

A ***Routing Table*** is a collection of rules that determines where packets should be forwarded according to their destination IP addresses.

A routing table generally contains:

- **Destination:** The network that should be reached.
- **Subnet Mask or Prefix:** Defines the destination network range.
- **Next Hop:** The next router or gateway to which the packet should be sent.
- **Interface:** The network interface through which the packet should leave.

For example:

```text
    Destination         Next Hop
    192.168.1.0/24       Directly Connected
    192.168.2.0/24       Directly Connected
    10.0.0.0/8           192.168.2.254
    0.0.0.0/0            192.168.1.254
```

The route:

```text
    0.0.0.0/0
```

Is known as the ***Default Route***.

It matches any IPv4 destination and is used when no more specific matching route exists.

When multiple routes match a destination, the router generally selects the route with the longest matching network prefix.

For communication to work correctly, packets must be able to reach their destination, and responses must also have a valid route back to their source.

- ### General functioning of Routers and Switches

Although routers and switches are both networking devices, they perform different tasks.

#### Switches

A ***Switch*** is a networking device responsible for connecting multiple devices within a Local Area Network (LAN).

A conventional switch operates at Layer 2 of the OSI Model and uses MAC addresses to forward Ethernet frames.

```text
                    Switch
                       |
           +-----------+-----------+
           |           |           |
        Device A    Device B    Device C
```

A switch learns the MAC addresses of connected devices and stores them in a MAC address table.

When a frame is received, the switch uses this table to determine which port should receive it.

If the destination MAC address is unknown, the switch generally floods the frame through the other relevant ports.

A conventional Layer 2 switch does not route packets between different IP networks.

#### Routers

A ***Router*** is a networking device responsible for connecting different networks and forwarding packets between them.

A router operates at Layer 3 of the OSI Model and uses IP addresses and routing tables to determine where packets should be forwarded.

```text
    Network A                              Network B

    Computer A                             Computer B
         |                                      |
      Switch A ----------- Router ----------- Switch B
```

Each router interface can be connected to a different network and is configured with an IP address belonging to that network.

The router examines the destination IP address of incoming packets and determines the appropriate route using its routing table.

#### Routers vs Switches

| Feature          | Switch             | Router              |
|------------------|--------------------|---------------------|
| OSI Layer        | Layer 2            | Layer 3             |
| Address Used     | MAC Address        | IP Address          |
| Main Purpose     | Connect Devices    | Connect Networks    |
| Forwarding Unit  | Ethernet Frame     | IP Packet           |
| Forwarding Table | MAC Address Table  | Routing Table       |

This comparison refers to conventional Layer 2 switches and Layer 3 routers. Some advanced switches are also capable of routing between networks.

- ### OSI Model

The ***OSI Model***, or ***Open Systems Interconnection Model***, is a conceptual model that divides network communication into seven different layers.

Each layer is responsible for a specific part of the communication process.

| Layer | Name         | Responsibility                     | Examples          |
|-------|--------------|------------------------------------|-------------------|
| 7     | Application  | Network services for applications  | HTTP, DNS, FTP    |
| 6     | Presentation | Data representation and formatting | Encoding          |
| 5     | Session      | Management of communication sessions | Session Control |
| 4     | Transport    | End-to-end data transmission       | TCP, UDP          |
| 3     | Network      | Logical addressing and routing     | IP, Routers       |
| 2     | Data Link    | Local network frame transmission   | Ethernet, Switches|
| 1     | Physical     | Transmission of raw bits           | Cables, Signals   |

```text
    +-----------------------+
    | 7. Application        |
    +-----------------------+
    | 6. Presentation       |
    +-----------------------+
    | 5. Session            |
    +-----------------------+
    | 4. Transport          | TCP / UDP
    +-----------------------+
    | 3. Network            | IP / Routers
    +-----------------------+
    | 2. Data Link          | MAC / Switches
    +-----------------------+
    | 1. Physical           | Cables / Signals
    +-----------------------+
```

Although all seven layers are important, NetPractice primarily focuses on:

- **Layer 2:** Communication between devices within a local network.
- **Layer 3:** IP addressing, subnetting and routing between networks.

Understanding Layer 4 is also useful for understanding the broader TCP/IP protocol suite.

## Instructions

- ### Requirements

The NetPractice project does not require any compilation.

To run the training interface, the following are required:

- The NetPractice training files provided by 42.
- A compatible web browser.
- A terminal capable of executing shell scripts.

- ### Running the Training Interface

Download and extract the NetPractice training files provided on the 42 Intra.

Navigate to the extracted directory:

```bash
    cd /path/to/net_practice
```

If necessary, grant execution permissions to the provided script:

```bash
    chmod +x run.sh
```

Run the training interface:

```bash
    ./run.sh
```

The training interface should open in the default web browser.

Enter your 42 login to begin the training exercises.

The project consists of 10 levels of increasing difficulty, each presenting a different networking configuration.

- ### Completing the Levels

For each level:

1. Read the communication goals displayed by the interface.
2. Analyse the provided network topology.
3. Identify the different networks and their address ranges.
4. Configure the missing or incorrect IP addresses.
5. Configure the appropriate subnet masks.
6. Configure gateways and routing tables where necessary.
7. Click the **Check again** button to validate the configuration.
8. Correct any remaining errors until all communication goals are satisfied.

When solving a level, it is important to verify that:

- Devices within the same subnet have compatible IP addresses and masks.
- No two devices within the same subnet share the same IP address.
- Network and Broadcast Addresses are not assigned to hosts.
- Different routed networks do not have overlapping address ranges.
- Gateways are reachable from their corresponding devices.
- Routing tables contain the necessary routes.
- Packets can reach their destination and return to their source.

- ### Exporting Configurations

After successfully completing a level, click the **Get my config** button to export its configuration file.

Repeat this process for all 10 levels.

Each exported file contains the configuration associated with its corresponding level.

The exported files should retain their original names and contents.

- ### Submission Requirements

The final Git repository must contain:

- The README.md file.
- The 10 exported configuration files, one for each completed level.

All 10 configuration files must be placed directly at the root of the Git repository, not inside a separate directory.

The repository should have a structure similar to the following:

```text
    NetPractice/
    ├── README.md
    ├── level1.json
    ├── level2.json
    ├── level3.json
    ├── level4.json
    ├── level5.json
    ├── level6.json
    ├── level7.json
    ├── level8.json
    ├── level9.json
    └── level10.json
```

The configuration filenames shown above are illustrative. The original filenames generated by the training interface should be preserved.

Before submitting, ensure that all 10 levels have been successfully completed and that their corresponding configuration files have been committed to the Git repository.

## Resources

- ### Networking Concepts Studied

The following networking concepts were studied throughout this project:

- TCP/IP protocol suite
- IPv4 addressing
- Binary and decimal IP address representation
- Subnet Masks
- CIDR notation
- Subnetting
- Network and Broadcast Addresses
- Private and Public IP Addresses
- Default Gateways
- Routing Tables and Default Routes
- MAC Addresses
- Routers and Switches
- Local Area Networks (LANs)
- OSI Model and its seven layers

- ### Documentation and References

#### TCP/IP and IPv4

- [RFC 791 - Internet Protocol](https://www.rfc-editor.org/rfc/rfc791)
- [RFC 9293 - Transmission Control Protocol](https://www.rfc-editor.org/rfc/rfc9293)
- [RFC 1918 - Address Allocation for Private Internets](https://www.rfc-editor.org/rfc/rfc1918)
- [Cloudflare - What is TCP/IP?](https://www.cloudflare.com/learning/ddos/glossary/tcp-ip/)

#### Subnet Masks and Subnetting

- [RFC 4632 - Classless Inter-Domain Routing (CIDR)](https://www.rfc-editor.org/rfc/rfc4632)
- [RFC 3021 - Using 31-Bit Prefixes on IPv4 Point-to-Point Links](https://www.rfc-editor.org/rfc/rfc3021)
- [Cloudflare - What is a Subnet?](https://www.cloudflare.com/learning/network-layer/what-is-a-subnet/)

#### Routers, Switches and Routing

- [Cloudflare - What is a Router?](https://www.cloudflare.com/learning/network-layer/what-is-a-router/)
- [Cloudflare - What is a Network Switch?](https://www.cloudflare.com/learning/network-layer/what-is-a-network-switch/)
- [Cloudflare - What is Routing?](https://www.cloudflare.com/learning/network-layer/what-is-routing/)

#### OSI Model

- [Cloudflare - What is the OSI Model?](https://www.cloudflare.com/learning/ddos/glossary/open-systems-interconnection-model-osi/)

#### Additional Learning Resources

- [Cisco Networking Academy](https://www.netacad.com/)
- [Practical Networking](https://www.practicalnetworking.net/)
- [Subnetting Practice](https://subnettingpractice.com/)

- ### Use of Artificial Intelligence

Artificial Intelligence (ChatGPT) was used as a complementary educational and documentation tool during the development of this README.

Its usage included:

- Explaining fundamental networking concepts.
- Clarifying TCP/IP addressing, subnet masks and CIDR notation.
- Providing examples of subnet calculations.
- Explaining Network and Broadcast Addresses.
- Clarifying the functioning of gateways, routers and switches.
- Providing explanations of routing tables and the OSI Model.
- Creating illustrative networking diagrams and tables.
- Suggesting relevant networking documentation and learning resources.
- Reviewing technical accuracy, grammar and Markdown formatting.
- Assisting in the organisation and completion of this README according to the project subject.

AI assistance was used to support the understanding and documentation of networking concepts rather than replace the learning process.