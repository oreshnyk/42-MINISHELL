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

### ROADMAP (TBD)

# 🧱 INFRAESTRUCTURA (setup inicial)
**Etiquetas:** `infra`, `setup`

- [ ] Crear estructura de carpetas (`src`, `include`, `libft`, etc.)
- [ ] Crear Makefile con reglas requeridas (`all`, `clean`, `fclean`, `re`, `bonus`)
- [ ] Integrar **libft** con su propio Makefile en `/libft`
- [ ] Configurar **readline** e input interactivo básico (mostrar prompt)
- [ ] Configurar manejo de errores y logs
- [ ] Crear documento interno de convenciones (nombres de funciones, estructuras, comentarios)

---

# 🧠 PARSER
**Etiquetas:** `parser`, `core`

- [ ] Implementar **tokenizer** (manejar espacios, comillas simples y dobles)
- [ ] Implementar **parser** para comandos simples y múltiples
- [ ] Detectar errores de sintaxis (pipes mal cerrados, redirecciones incompletas)
- [ ] Construcción de estructura de comandos (`t_command`, por ejemplo)
- [ ] Implementar soporte para múltiples comandos conectados por `|`
- [ ] Manejar redirecciones `<`, `>`, `>>`, `<<` en el parser
- [ ] Detectar y separar **built-ins** de comandos externos

---

# ⚙️ EJECUCIÓN DE COMANDOS
**Etiquetas:** `exec`, `builtin`, `core`

- [ ] Ejecutar comandos externos usando `execve` con `$PATH`
- [ ] Implementar built-in: `echo` con opción `-n`
- [ ] Implementar built-in: `cd` con rutas relativas y absolutas
- [ ] Implementar built-in: `pwd`
- [ ] Implementar built-in: `export`
- [ ] Implementar built-in: `unset`
- [ ] Implementar built-in: `env`
- [ ] Implementar built-in: `exit`

---

# 🔁 REDIRECCIONES Y PIPES
**Etiquetas:** `redirections`, `pipes`, `core`

- [ ] Implementar redirección de entrada (`<`)
- [ ] Implementar redirección de salida (`>`)
- [ ] Implementar redirección en modo append (`>>`)
- [ ] Implementar **heredoc** (`<<`)
- [ ] Implementar ejecución con pipes (`|`) entre múltiples comandos

---

# 💲 EXPANSIÓN DE VARIABLES
**Etiquetas:** `expansion`, `env`

- [ ] Implementar expansión de variables de entorno (`$VAR`)
- [ ] Implementar expansión de `$?` (estado de último comando)
- [ ] Manejar variables dentro de comillas dobles correctamente
- [ ] Evitar expansión dentro de comillas simples

---

# 🔔 MANEJO DE SEÑALES
**Etiquetas:** `signals`, `input`

- [ ] Manejar **Ctrl-C** para cancelar entrada y mostrar nueva línea
- [ ] Manejar **Ctrl-D** para salir del minishell
- [ ] Manejar **Ctrl-\\** para que no tenga efecto
- [ ] Usar una sola variable global (solo número de señal recibida)
- [ ] Configurar `sigaction` y `signal` según sea necesario

---

# 🧪 TESTING Y VALIDACIÓN
**Etiquetas:** `testing`, `debug`, `review`

- [ ] Crear script de pruebas (`test.sh`) con comandos comunes
- [ ] Verificar comportamiento frente a entradas inválidas
- [ ] Ejecutar con **valgrind** para revisar leaks
- [ ] Asegurar que no hay segfaults, double free, etc.
- [ ] Comparar resultados con **bash** para cada funcionalidad
- [ ] Validar comportamiento con redirecciones múltiples
- [ ] Validar que pipes funcionan en cadena

---

# 🧼 MANTENIMIENTO Y NORMINETTE
**Etiquetas:** `style`, `norm`

- [ ] Asegurar cumplimiento de **Norminette** en todos los `.c` y `.h`
- [ ] Dividir código en funciones limpias y reutilizables
- [ ] Eliminar funciones no utilizadas o debugging
- [ ] Documentar funciones clave (`///`, comentarios)
