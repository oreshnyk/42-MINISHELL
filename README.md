# 42-MINISHELL
42 Project - Minishell

## 🔧 Phase 1: Infrastructure and Project Structure

This project implements a bash-like shell with a well-organized modular structure.

### Project Structure

```
42-MINISHELL/
├── includes/                 # Headers (.h)
│   └── minishell.h          # Global structures and prototypes
├── src/                     # Source code (.c)
│   ├── main/                # Entry point
│   │   └── main.c           # Main loop, initialization and exit
│   ├── parser/              # Tokenization and syntax analysis
│   │   ├── lexer.c          # Splits input into tokens
│   │   ├── parser.c         # Interprets commands, pipes and redirections
│   │   └── expand/          # Variable expansion ($VAR, $HOME, $?)
│   │       └── expand.c     # Variable expansion logic
│   ├── execution/           # Command execution
│   │   ├── exec.c           # fork + execve for external commands
│   │   ├── pipes.c          # Pipe handling (|)
│   │   └── redirections.c   # Redirection handling (<, >, >>, <<)
│   ├── builtins/            # Built-in shell commands
│   │   ├── cd.c             # Change directory
│   │   ├── echo.c           # Print arguments
│   │   ├── exit.c           # Exit shell
│   │   ├── env.c            # Display environment variables
│   │   ├── export.c         # Set environment variables
│   │   ├── unset.c          # Remove environment variables
│   │   └── pwd.c            # Print working directory
│   └── utils/               # Utility functions
│       ├── signals.c        # Signal handling (Ctrl+C, Ctrl+\)
│       ├── env_utils.c      # Environment variable utilities
│       └── error.c          # Error messages and handling
├── libft/                   # Custom C library
│   ├── ft_*.c               # All libft source files (44 functions)
│   ├── libft.h              # Libft header file
│   └── Makefile             # Libft compilation
├── obj/                     # Object files (created during compilation)
└── Makefile                 # Main compilation file
```

### Building the Project

```bash
make        # Compile the project
make clean  # Remove object files
make fclean # Remove object files and executable
make re     # Rebuild everything
make help   # Show available targets
```

### Features (Phase 1 Complete)

✅ **Infrastructure Setup**
- Modular project structure
- Organized source files by functionality
- Updated Makefile with proper dependencies
- Integration with libft
- Readline library integration (prepared)
- Basic error handling system (prepared)

### Next Phases TBD?

🔲 **Phase 2: Basic Shell Loop with Readline**
🔲 **Phase 3: Lexer and Parser Implementation**
🔲 **Phase 4: Built-in Commands**
🔲 **Phase 5: Command Execution**
🔲 **Phase 6: Pipes and Redirections**
🔲 **Phase 7: Signal Handling**
🔲 **Phase 8: Variable Expansion**                  
