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

### Note - All libraries are dynamically linked. If you want you can link statically, but static compilation is heavily dependant on the computer's environment and will have a
### different process for each computer. Generally, you will need to compile or download the static libraries required, and change CMakeLists to compile statically.

Linux
	Tier 1 - Debian based / Ubuntu (apt)
	Tier 2 - RHEL, OpenBSD, any other distro etc.
Windows
	Tier 2 - Windows 11 / 10

## Installaion - Linux

Install the required sofware using a compatible packagemanager (apt). Make sure to also install a compiler, like g++.

sudo apt install wget cmake git pkg-config

Install the required packages (apt)

sudo apt install qt6-base-dev libboost-all-dev libargon2-dev nlohmann-json3-dev libcrypto++-dev

Now pull the github repo and cd

git clone https://github.com/MineLabs505/Simple-Password-Management-Software.git

cd Simple-Password-Management-Software/Simple-Password-Management-Software/

### Note - We're now going to configure CMake and build the project. CMake often throws errors if an installation directory exceeds a certain length. For example, building the project under
### C:\Very\long\path\Simple-Password-Management-Software\Simple-Password-Management-Software\build could cause CMake to fail. Consider moving all files in the ./CMakeLists.txt directory
### to something like C:\proj\. This also applies to linux installations as well.

Make a build directory and configure cmake

mkdir build && cd build

cmake -B . -S ../ -DCMAKE_BUILD_TYPE=Release

If cmake complains about not being able to find a specific library or package, look at the logs displayed and make sure you've installed all the required packages and restart your terminal. 
You may need to remove and re-make the ./build directory before restarting the cmake config command above.

Now build the project in the build directory

cmake --build .

You should now have a built ELF executabe in the build directory. Run the file to get started! Libraries should be dynamically linked, so you can delete the github project and all of
the build directory and just keep the ELF.

## Installation - Windows

For Windows, we'll need to install some Visual Studio tools for C++ development. Open a browser and type in "visual studio download." The first link should take you to microsoft's download
page where you can download Visual Studio Community. 

Once you've ran the executable, select the option "Desktop development with C++" and install.

While VS is installing, download git if you haven't already. Just search up git download in a browser, select the first result, and download the .exe for windows. Run the installer and
set up git how you want it.

Once the installation is done, clone the repo in powershell by running git clone https://github.com/MineLabs505/Simple-Password-Management-Software.git. From the search bar, open a
Developer PowerShell for VS (or open terminal and from the newtab drop down menu, select Developer PowerShell for VS), and change your current working directory to the directory containing
vcpkg.json.

### Note - We're now going to configure CMake and build the project. CMake often throws errors if an installation directory exceeds a certain length. Building the project under
### C:\Very\long\path\Simple-Password-Management-Software\Simple-Password-Management-Software\build could cause CMake to fail. Consider moving all files in the ./CMakeLists.txt directory
### to something under C:\proj\. This also applies to linux installations as well. For windows specifically, I would be safe and move project files to something like C:\proj.
### You don't want to risk recompiling everyting again after compiling for a couple of hours. :)

Now your current working directory should have a vcpkg.json file. We need to configure a builtin-baseline. Run vcpkg x-update-baseline --add-initial-baseline. Vcpkg might throw an error
saying the isntance requires a manifest ..., ignore it. Vcpkg.json should now have a builtin-baseline line at the end of the file.

Now we can make the build directory and configure.

mkdir build
cd build
cmake -B . -S ../ -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"

Sit back and relax, this process will take a while! If you run into any errors, read the logs and errors printed out on the terminal. If that doesn't work, consider wiping your PC
or reinstalling Visual Studio and try again! (This project was an absolute pain to set up on windows.) I've had instances where vcpkg randomly failed to compile libraries like Qt6,
and reinstalling Visual Studio and trying everything from scratch again managed to fix it.

If you ever need to reconfigure cmake, make sure to delete the ./build directory, remake it, and try again. Failing to do so will start configuration from where you left off,
meaning any errors encountered will show up again.

Once cmake is configured, build.

cmake --build . --config Release

Hopefully everything compiles! You should have an .exe under ./build/Release/. *There is a high likely-hood a Qt platform plugin is missing.* In the directory where the .exe is located,
create a folder named "platforms". Under your ./build directory, copy the ./vcpkg-installed/x64-windows/Qt6/plugins/platforms/qwindows.dll file under the platforms directory you just made.
It should now run. You are free to delete the github repo, as well as any build files. Just make sure to keep ALL files and libraries currently under the ./build/Release directory together, 
and move the directory to wherever you want. Feel free to remove git or Visual Studio if you would like.

## Questions and wrapping up
Features, complaints, threats, suggestions, etc? Email me with any inquiries: mine.labs10@gmail.com. 

This project was created by one person - myself - as a fun side project! While useful and fun, I have no plans to continue its development by adding new features or fixing any bugs.
Feel free to modify the source code or customize it yourself. Just make sure to give proper credit where its due!