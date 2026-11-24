*This activity has been created as part of the 42 curriculum by ycao*

# Description
**get_next_line** is a function that returns a line read from a file descriptor.(including `\n`)  
If there is nothing else to read or if an error occurred, it should return NULL.

**Static variables**, which retain their value between multiple function calls, are used in this project.

## Algorithm
### 1. Reading and accumulating data

The project uses `read()` system call to retrieve data from a file descripter in chunks of `BUFFER_SIZE`.  
Instead of reading the whole file, the function accumulates the data by BUFFER_SIZE in a ***static buffer*** untill a `\n` is encountered or reach the end of a file.
### 2. Extracting a line

Once the `\n` is found, the function will extract the line (everything before `\n` with `\n` included) and return the line to the function caller.

If no `\n` is found, the function will continue reading untill it encounters a `\n` or the end of the file. 
### 3. Managing remaining characters

After extracting a line, the remaining data will be moved to the beging of the ***static buffer*** with `ft_memmove`, which allows the next call to continue reading data from the remaining content. 

### 4. Error handeling and end of file

- If `read()` returns a positive value, the function will append the data to the ***static buffer***.
- If `read()` returns 0, the end of a file is reached. All the remaining data willbe returned as a line.
- If `read()` returns -1, a reading error occurs and the function returns NULL.

### Justification

This approach avoids loading the entire file into memory and reduces unnecessary system calls.

# Instructions

Compile the source file together with the program:  
example : `cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 <files>.c`

`BUFFER_SIZE` is a preprocessor macro that defines the maximum number of bytes read by each `read()` call.

# Resources
C manual pages — `man 2 read` `man 3 malloc` `man 3 free`


## AI usage
In this project, AI tools are used in understanding new concepts and as an aid for writing auxiliary scripts—specifically for test automation and debugging. All the codes are original from myself.

