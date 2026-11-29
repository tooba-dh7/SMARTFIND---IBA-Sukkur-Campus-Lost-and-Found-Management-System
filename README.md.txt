# SMARTFIND – IBA Sukkur Campus Lost & Found Management System



## Project Overview



SMARTFIND is a menu-driven C++ console application developed to manage lost and found items at IBA Sukkur Campus. It helps students report lost or found items, search for items, check possible matches, and submit claims. The admin can manage item records and review claims.



The project uses structures, arrays, functions, loops, conditional statements, and file handling.



## Features


- Student registration and login

- Admin login
- Report lost items

- Report found items
- View all reported items

- Search items by name or location

- Check possible matches between lost and found items

- Submit claims for items
- View personal reports and claims

- Edit personal item reports

- Admin can view registered users and item records

- Admin can manage item status and review claims

- Save records in files

- Load saved records when the program starts



## Information Stored



The system manages three main types of records:



**1. User Information**

- User ID

- Name

- Username

- Password



**2. Item Information**

- Item ID
- Item Name

- Description

- Category

- Color

- Location

- Date

- Item Status



**3. Claim Information**

- Claim ID

- User ID

- Item ID

- Claim Status



## Technologies Used


- Programming Language: C++

- Concepts: Structures, Arrays, Functions, Loops, Conditional Statements, Searching, File Handling

- Files:

  - `smartfind_users.txt`

  - `smartfind_items.txt`

  - `smartfind_claims.txt`



## How to Run


1. Open the C++ source file in a C++ IDE or compiler.

2. Compile the program.

3. Run the compiled program.

4. Select an option from the main menu.

5. Register or log in as a student, or log in as an admin.

6. Follow the instructions displayed on the screen.



Example using a terminal with a C++ compiler:



```bash

g++ main.cpp -o smartfind

./smartfind


```

On Windows, run:



```bash

g++ main.cpp -o smartfind.exe

smartfind.exe


## File Handling


The program stores user, item, and claim records in separate text files. When the application starts, it loads previously saved records. Whenever records are added or updated, the program saves the updated information so it can be used in the next run.



## Sample Menu


plain text


===== SMARTFIND - IBA SUKKUR CAMPUS =====


1. Student Registration

2. Student Login

3. Admin Login

0. Exit




### Student Dashboard



plain text


===== STUDENT DASHBOARD =====


1. Report Lost Item

2. Report Found Item

3. View All Items

4. Search Items

5. Check Possible Matches

6. Submit Claim

7. View My Reports

8. Edit My Report

0. Logout




### Admin Dashboard


The admin can view users and item records, manage item statuses, review claims, and view system statistics.



## Project Purpose


The purpose of SMARTFIND is to provide a simple digital solution for managing lost and found items at IBA Sukkur Campus. It reduces the difficulty of finding lost belongings and helps students and administration manage item records efficiently.



## Author


- Tooba Khan 


## Course


- Computer Programming (C++)