# Inferno64 for Apple Silicon

This fork adds a macOS port of the Inferno emulator for Apple Silicon. It builds on the Linux ARM64 support in [caerwynj/inferno64](https://github.com/caerwynj/inferno64).

The emulator (`emu`) runs as a native ARM64 process on macOS. Inside it, you can compile and run Limbo programs, use the Inferno shell, and open the graphical desktop through XQuartz. The macOS port currently runs Dis bytecode in the interpreter. JIT compilation and audio are unsupported on macOS.

## Build and run on macOS (Apple Silicon)

Install the Xcode Command Line Tools with `xcode-select --install`. The default build also needs the X11 headers and libraries provided by [XQuartz](https://www.xquartz.org/).

From the root of this repository, run the following commands to build Inferno and start its window manager.

```sh
export ROOT=$PWD
export objtype=arm64
export PATH=$PATH:$ROOT/MacOSX/$objtype/bin
./makemk.sh
mk mkdirs
mk install
emu -g1024x768 wm/wm
```

In XQuartz settings, turn on **Input → Emulate three button mouse** to use Option-click and Command-click for Inferno's middle and right mouse buttons.

## Build and run on Linux (amd64)

On Debian or Ubuntu, install the build dependencies.

```sh
sudo apt install libx11-dev libxext-dev linux-libc-dev libpulse-dev
```

From the root of this repository, build the tools and start the Inferno shell.

```sh
export ROOT=$PWD
export objtype=amd64
export PATH=$PATH:$ROOT/Linux/$objtype/bin
./makemk.sh
mk mkdirs
mk install
emu
```

At the Inferno shell prompt, run `wm/wm &` to start the window manager.

## About Inferno

Inferno® is a distributed operating system, originally developed at Bell Labs, but now developed and maintained by Vita Nuova® as Free Software.  Applications written in Inferno's concurrent programming language, Limbo, are compiled to its portable virtual machine code (Dis), to run anywhere on a network in the portable environment that Inferno provides.  Unusually, that environment looks and acts like a complete operating system.

The use of a high-level language and virtual machine is sensible but mundane. The interesting thing is the system's representation of services and resources.  They are represented in a file-like name hierarchy.  Programs access them using only the file operations open, read/write, and close.  The 'files' may of course represent stored data, but may also be devices, network and protocol interfaces, dynamic data sources, and services.  The approach unifies and provides basic naming, structuring, and access control mechanisms for all system resources.  A single file-service protocol (the same as Plan 9's 9P) makes all those resources available for import or export throughout the network in a uniform way, independent of location. An application simply attaches the resources it needs to its own per-process name hierarchy ('name space').

The system can be used to build portable client and server applications. It makes it straightforward to build lean applications that share all manner of resources over a network, without the cruft of much of the 'Grid' software one sees.

Inferno can run 'native' on various ARM, PowerPC, SPARC and x86 platforms but also 'hosted', under an existing operating system (including AIX, FreeBSD, Irix, Linux, MacOS X, Plan 9, and Solaris), again on various processor types.

This project includes source for the basic applications, Inferno itself (hosted and native), all supporting software, including the native compiler suite, essential executables and supporting files.
