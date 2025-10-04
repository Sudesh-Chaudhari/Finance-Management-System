# Personal Finance Management System (C++ & SQLite)

A C++ console-based application designed to help users manage their monthly income, expenses, and maintenance costs — while automatically generating 5-year financial projections. The system uses SQLite for persistent data storage and focuses on real-world financial tracking and projection logic.
---

## Features
- Add and manage monthly salary, expenses, and maintenance costs
- Automatically allocate 10% for investment and 10% for emergency fund
- Calculate remaining balance after deductions
- Generate 5-year financial projections with salary growth option
- Store and display all data using SQLite database
- Simple, structured CLI interface

---

## Tech Stack

- Language: C++
- Database: SQLite3
- Compilation Command:
```bash
g++ main.cpp -o main -lsqlite3
```

---

## Project Structure

```graphql
├── main.cpp              # Core application logic
├── DatabaseManager.h     # Handles SQLite operations
├── Database.db           # SQLite database file (auto-created)
└── README.md             # Project overview
```

---

## How to Run

- Clone the repository
- Open terminal in the project folder
- Compile the program:
```bash
g++ main.cpp -o main -lsqlite3
```
- Run the executable:
```bash
./main
```
- Follow the on-screen instructions to input salary, expenses, and maintenance details.

---

## Future Enhancements

- Add data visualization for projections
- Export reports to PDF or CSV
- Build a GUI version using Qt or ImGui
- Include AI-based spending analysis

---

## Contributing
Contributions are welcome! Feel free to fork the repo, open issues, or submit pull requests.

---

## License

![C++](https://img.shields.io/badge/language-C++-blue)
![License](https://img.shields.io/badge/license-MIT-green)

---

## Contact
For queries or collaborations, reach me via:

- Email: chaudharisudesh0412@gmail.com
- LinkedIn: [Sudesh Chaudhari](https://www.linkedin.com/in/sudesh-chaudhari)