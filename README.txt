A mini and basic server only capable of running HTTP.
Very simple with traditional running of the uri inside of the cwd as the workspace.
Free for anyone to copy at will, no attribution required (however note that you encounter some bugs with thorough use).
Source and precompiled executables are only for linux/unix.

-- Structure --

The h.h file is the global header file with dependecies and declarations.
The main.c file contains the main runtime for the server with a forever lisen and accept loop.
The helper.c file containes helper functions for the main.c and other.
The rio.c (robust io) file contains the functions for IO with the sockets.

(These arn't compiled with the server. Are separate executables)
The echo.c file contains a runtime for the echo executable, sending back whatever arguments it recieved.
The index.c file contains a runtime for the index executable, dynamic content for the index page

The cwd directory is used by the server for webpages and is the platform for the site/server.
The server scans and sends to the clients a list of the contents of this directory.
Hidden files are exempt, however, there is nothing stopping a direct lookup.
When loading a file with a direct link, http://localhost:xxxx/echo for example, the server sends a dynamic respones in accordance with the file's type.
For executables, it forks and run the file and links the stdout to the client (you still need to create a header, writeHead()).
For directories, it runs index with the argv[0] being the target directory, display a map of the directory.
For any other file, it sends the contents with the Content-type tag based off the file extension.
This directory is hardcoded along with some other files.
Static files that shouldn't be moved include:
    index           the exe run for home page,
    index.html      the html page that the index exe sends to the client, each <!--MARKER--> acts as a insert point,
    error.html      the html page that is used for error pages, uses printf formatting

-- Building --

To compile server with gcc run
>   gcc main.c helper.c rio.c -o server
To compile echo with gcc run
>   gcc echo.c helper.c rio.c -o cwd/echo
To compile index with gcc run
>   gcc index.c helper.c rio.c -o cwd/index

To run/start the server run
>   ./server <PORT_NUMBER>
where PORT_NUMBER is the port that you want it to lisen too.
It uses the wildcard, 0.0.0.0, so any IP would work.

-- Notes --

If you actually took the time to read all this then you've offically reached the undersid of the internet.
This project was based from The Tiny Web Server from CS:APP 3e however I've went in my own direction.
Every file probably has 15 bugs and exploits so if you did plan on copying it for your own use case I highly suggest you move on to a more properly made library.
However, on your way out leave a like or comment or something so I know someone has seen this.
