# ONIMITSU

ONIMITSU is a lightweight client/server term messenger written in C.

It features a custom TCP protocol, a CLI interface, configurable client and server components, and is designed to be portable across Linux distributions (i think).

ONIMITSU est un logiciel de messagerie en mode client/serveur léger, écrit en C.

Il intègre un protocole TCP personnalisé, une interface CLI, des composants client et serveur configurables, et est conçu pour être portable d'une distribution Linux à l'autre (je crois).

(flemme de tout trad normalement vous comprendrez)

---

## Features

- Client/server architecture
- Multi-user messaging
- Lightweight custom protocol
- Colored terminal interface
- Configurable client
- Configurable server
- Thread-safe networking
- CMake build system
- Debian package support
- Arch Linux package support

---

## Requirements

### Runtime

- Linux
- POSIX threads

### Build dependencies

Debian / Ubuntu

```bash
sudo apt update
sudo apt install build-essential cmake
```

Arch Linux

```bash
sudo pacman -S base-devel cmake
```

Fedora

```bash
sudo dnf install gcc gcc-c++ cmake make
```

---

## Building

Clone the repository.

```bash
git clone https://github.com/Nitioshe/Onimitsu.git
cd Onimitsu
```

Create a build directory.

```bash
mkdir build
cd build
```

Generate the build files.

```bash
cmake ..
```

Compile.

```bash
make -j$(nproc)
```

The resulting binaries are:

```
onimitsu_client
onimitsu_server
```

---

## Installing from source

Compile first.

```bash
mkdir build
cd build
cmake ..
make
```

Install system-wide.

```bash
sudo make install
```

This installs:

```
/usr/bin/onimitsu_client
/usr/bin/onimitsu_server

/etc/onimitsu/client.conf
/etc/onimitsu/server.conf
```

---

## Debian package

Build the Debian package.

```bash
dpkg-buildpackage -us -uc
```

Install.

```bash
sudo dpkg -i ../onimitsu_*.deb
```

If dependencies are missing.

```bash
sudo apt install -f
```

---

## Arch Linux

Build and install.

```bash
cd packaging/arch
makepkg -si
```

---

## Configuration

### Client

```
/etc/onimitsu/client.conf
```

Example:

```ini
[SERVER]

host=127.0.0.1
port=4242


[CLIENT]

username=
```

---

### Server

```
/etc/onimitsu/server.conf
```

Example:

```ini
HOST=0.0.0.0
PORT=4242
```

---

## Running

Start the server.

```bash
onimitsu_server
```

Start the client.

```bash
onimitsu_client
```

---

## Project structure

```
Onimitsu/
├── client/
│   ├── config/
│   ├── include/
│   └── src/
│
├── server/
│   ├── config/
│   ├── include/
│   └── src/
│
├── shared/
│   ├── include/
│   └── src/
│
├── packaging/
│   ├── arch/
│   └── debian/
│
├── build/
├── CMakeLists.txt
└── README.md
```

---

## Network

Default server address:

```
127.0.0.1
```

Default port:

```
4242
```

These values can be changed in:

```
/etc/onimitsu/client.conf
/etc/onimitsu/server.conf
```

---

## Cleaning the build

```bash
rm -rf build
```

or

```bash
rm -rf build obj-*
```

---

## Roadmap of possible options

- User authentication
- Chat rooms
- Private messaging
- File transfer
- End-to-end encryption
- Plugin system
- Logging
- IPv6 support
- TLS support

---

## License

This project is released under the MIT License.