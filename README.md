# Competitive Programming Submission Management System

[![C](https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white)](https://www.cprogramming.com/)
[![License](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Status](https://img.shields.io/badge/Status-Complete-green.svg)]()

A robust and efficient C-based system designed to process, analyze, and manage competitive programming contest submissions. This project provides comprehensive tools for handling submission data, generating statistics, creating rankings, and managing the complete lifecycle of programming contest entries.

## 🚀 Features

### Core Functionality
- **Submission Processing**: Parse and validate TSV-formatted submission data
- **Statistics Generation**: Comprehensive analysis of submission patterns and success rates
- **Dynamic Ranking System**: Generate competitive rankings based on multiple criteria
- **Flexible Sorting**: Multiple sorting algorithms for different use cases
- **Memory Management**: Efficient memory allocation and cleanup
- **Data Validation**: Robust error handling and data integrity checks

### Advanced Capabilities
- **Multi-Problem Support**: Handle contests with multiple programming problems (A, B, C, etc.)
- **User Group Management**: Distinguish between students and professors
- **Submission States**: Track pending vs. final submission statuses
- **Result Classification**: Categorize submissions by various error types
- **Performance Metrics**: Calculate points, attempts, and success rates

## 📁 Project Structure

```
submission/
├── main.c                 # Main application logic and test functions
├── lista.h               # Linked list data structure interface
├── our_ints.h            # Integer utility functions interface
├── our_doubles.h         # Double utility functions interface
├── lista.c               # Linked list implementation
├── our_ints.c            # Integer utility functions
├── our_doubles.c         # Double utility functions
├── exemplo.tsv           # Sample submission data file
└── README.md             # This file
```

## 🏗️ Architecture

### Data Structures
- **Submissions**: Core structure for contest submissions
- **Ranking**: Structure for competitive rankings
- **Problems**: Problem-specific statistics tracking
- **Linked Lists**: Efficient data organization and manipulation

### Key Components
- **File I/O**: TSV parsing and output generation
- **Enumeration System**: Type-safe status and result handling
- **Sorting Algorithms**: Multiple comparison functions for different criteria
- **Memory Management**: Dynamic allocation with proper cleanup

## 🛠️ Installation & Usage

### Prerequisites
- C compiler (GCC, Clang, or MSVC)
- Make utility (optional)

### Compilation
```bash
# Using GCC
gcc -o projeto_1 main.c lista.c our_ints.c our_doubles.c -Wall -Wextra

# Using Clang
clang -o projeto_1 main.c lista.c our_ints.c our_doubles.c -Wall -Wextra
```

### Execution
```bash
# Run the ranking test (default)
./projeto_1

# Input: Provide TSV filename when prompted
# Example: exemplo.tsv
```

## 📊 Data Format

The system processes TSV (Tab-Separated Values) files with the following structure:

| Field | Description | Example |
|-------|-------------|---------|
| Submission ID | Unique identifier | 836 |
| Timestamp | Submission date/time | 2023/03/16 18:53 |
| Points | Earned points | 0 |
| Group | User category | students/profs |
| Login | User identifier | Grey_Rino_54806 |
| Team Name | Full team name | Grey Rino 54806 |
| Problem | Problem identifier | G |
| Language | Programming language | C |
| Result | Submission outcome | Compile Time Error |
| State | Submission status | pending/final |

## 🔧 Test Functions

### Available Tests
1. **`teste_leitura_simples`**: Basic file reading and accepted submission filtering
2. **`teste_estatisticas`**: Problem-specific statistics generation
3. **`teste_atualizacao`**: Submission updates and point modifications
4. **`teste_ordenacao`**: Multiple sorting algorithms demonstration
5. **`teste_ranking`**: Complete ranking system generation

### Running Specific Tests
Modify the `main()` function in `main.c` to call different test functions:

```c
int main(void)
{
    // Choose one of the following:
    teste_leitura_simples();
    teste_estatisticas();
    teste_atualizacao();
    teste_ordenacao();
    teste_ranking();  // Default
    return 0;
}
```

## 📈 Sorting Algorithms

The system supports multiple sorting criteria:

- **Number Ascending/Descending**: Sort by submission ID
- **Alphabetical**: Sort by user names
- **Problem-based**: Sort by problem identifiers
- **Ranking**: Sort by total points and attempts

## 🎯 Use Cases

- **Programming Contests**: Manage submission data and generate rankings
- **Educational Institutions**: Track student performance in coding assignments
- **Competition Platforms**: Analyze submission patterns and success rates
- **Research**: Study programming contest dynamics and participant behavior

## 🔍 Error Handling

The system categorizes submissions by various error types:
- Compile Time Errors
- Runtime Errors
- Wrong Answers
- Time/Memory Limit Exceeded
- Presentation Errors
- Invalid Functions

## 🚧 Limitations & Considerations

- **File Size**: Designed for moderate-sized datasets
- **Memory**: Dynamic allocation requires sufficient system memory
- **Platform**: Primarily tested on Windows (PowerShell environment)
- **Input Format**: Requires strict TSV formatting

## 🤝 Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## 📝 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 👨‍💻 Author

**Brandon Mejia** - [GitHub Profile](https://github.com/kanekitakitos)

## 🙏 Acknowledgments

- **Pedro Guerreiro** - Original utility function libraries (`our_ints.h`, `our_doubles.h`)
- **C Programming Community** - Best practices and standards
- **Competitive Programming Community** - Inspiration and use cases

## 📞 Support

If you encounter any issues or have questions:
- Open an issue on GitHub
- Check the code comments for implementation details
- Review the sample data file (`exemplo.tsv`) for format examples

---

⭐ **Star this repository if you find it useful!**
