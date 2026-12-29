# Linux-commands
The goal of this project is to recreate some simple Linux commands in C for educational purposes. None of the code in this repository comes from the binaries of the original commands; the following code consists simply of reimplementations intended to help users become more familiar with the C language. Keep in mind that the goal is to reproduce the functionality, not to actually create the command from scratch.

There are versions of the code for Windows and Unix; the versions adapted for Unix have a `U` in their names. Some codes did not need to be rewritten. 

## Compile a program

To compile and run a program from the terminal, simply use the following command:

```bash
gcc programname.c -o programname
```

And to run that program:

```bash
./programname.exe
```

If you want to use the debugger to find errors, just run the following commands:

```bash
gcc -g programname.c -o programname
```

And to run that program:

```bash
gdb ./programname.exe
```

### Makefile 
Using the Makefile is a good idea if you want to compile everything at once:

```bash
make           # Linux / macOS
```
```bash
mingw32-make   # Windows
```

To compile a specific exercise:

```bash
make cd/cd.exe
```

To clean every .exe:

```bash
make clean           # Linux / macOS
```
```bash
mingw32-make clean   # Windows
```

### Project Structure:

- `echo`: Folder containing the reimplemented source code for echo command.
- `pwd`: Folder containing the reimplemented source code for the pwd command.
- `ls`: Folder containing the reimplemented source code for the ls command.
- `cd`: Folder containing the reimplemented source code for the cd command. 
- `grep`: Folder containing the reimplemented source code for the grep command.
- `mv`: Folder containing the reimplemented source code for the mv command. 
- `cp`: Folder containing the reimplemented source code for the cp command.
- `date`: Folder containing the reimplemented soure code for the date command.
- `touch`: Folder containing the reimplemented soure code for the touch command.
- `mkdir`: Folder containing the reimplemented soure code for the mkdir command.
- `rmdir`: Folder containing the reimplemented soure code for the rmdir command.