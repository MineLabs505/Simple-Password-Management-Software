# Simple Password Management Project

_An insecure way to store your passwords_

## About
A simple password management software made in C++ I created as a fun project to teach myself more about C++. Uses argon2 key derivation with a salt to securely encrypt all of your passwords
using AES256 encryption when writing to disk. Runs a GUI using qt6, supports CRUD operations as well as a search functionality.

## WARNING
If it wasn't obvious by now, don't use the software to store any sensitive information. The program is a passion project and not meant to be a KeePass alternative. Vulnerable to a lot of
stuff, like memory reading attacks etc. See what fun stuff you can break using the software!

## Support

Running the software on linux is going to be the easiest way to install to your machine. A guide has been provided and tested for Debian based distros. Theoretically, the program should
run on any linux based system, as long as you use a package manager that supports all the required packages. I'm just too lazy to verfiy if it works on other distros.
On windows, vcpkg is used to install everything and a guide has been provided. Vcpkg takes a while to compile, is slow, has a million failure points and can break randomly
(especially when dealing with Qt6). Although the guide uses vcpkg, you can also try another package manager like MSYS2, just install all required packages and you should be good to go.

Linux
	Tier 1 - Debian based / Ubuntu (apt)
	Tier 2 - RHEL, OpenBSD, any other distro etc.
Windows
	Windows 11 / 10

## Installaion - Linux

Install the required sofware using a compatible packagemanager (apt). Make sure to also install a compiler, like g++.

sudo apt install wget cmake git pkg-config

Install the required packages (apt)

sudo apt install qt6-base-dev libboost-all-dev libargon2-dev nlohmann-json3-dev libcrypto++-dev

Now pull the github repo and cd

git clone https://github.com/MineLabs505/Simple-Password-Management-Software.git

cd Simple-Password-Management-Software/Simple-Password-Management-Software/

Make a build directory and configure cmake

mkdir build && cd build

cmake -B . -S ../ -DCMAKE_BUILD_TYPE=Release

If cmake complains about not being able to find a specific library or package, look at the logs displayed and make sure you've installed all the required packages and restart your terminal. 
You may need to remove and re-make the ./build directory before restarting the cmake config command above.

Now build the project in the build directory

cmake --build .

You should now have a built ELF executabe in the build directory. Run the file to get started!

## Installation - Windows

For Windows, we'll need to install some Visual Studio tools for C++ development. Open a browser and type in "visual studio download." The first link should take you to microsoft's download
page where you can download Visual Studio Community. 

Once you've ran the executable, select the option "Desktop development with C++" and install. 

