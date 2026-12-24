# Linux-commands
The goal of this project is to recreate some simple Linux commands in C for educational purposes. None of the code in this repository comes from the binaries of the original commands; the following code consists simply of reimplementations intended to help users become more familiar with the C language. Keep in mind that the goal is to reproduce the functionality, not to actually create the command from scratch.

Since the code was developed in a Windows environment, it is not portable; it must be modified to run in Unix environments.

## Compile a program

To compile and run a program from the terminal, simply use the following command:

```bash
gcc programname.c -o programname
```

And to run that program:

```bash
./programname.exe
```

## Compile with debugger
If you want to use the debugger to find errors, just run the following commands:

```bash
gcc -g programname.c -o programname
```

And to run that program:

```bash
gdb ./programname.exe
```

### Project Structure:

- `echo`: Folder containing the reimplemented source code for echo command.
- `pwd`: Folder containing the reimplemented source code for the pwd command.
- `ls`: Folder containing the reimplemented source code for the ls command.
- `cd`: Folder containing the reimplemented source code for the cd command. 
<<<<<<< HEAD
- `grep`: Folder containg the reimplemented source code for the grep command.
- `mv`: Folder containg the reimplemented source code for the mv command. 
- `cp`: Folder containg the reimplemented source code for the cp command.
- `touch`: Folder containg the reimplemented source code for the touch command.
=======
- `grep`: Folder containing the reimplemented source code for the grep command.
- `mv`: Folder containing the reimplemented source code for the mv command. 
- `cp`: Folder containing the reimplemented source code for the cp command.
- `date`: Folder containing the reimplemented soure code for the date command.
>>>>>>> 97cf5167b2744f5050d0ba603b6bf537ee357c02
