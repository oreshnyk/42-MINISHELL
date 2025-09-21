
# 42 Project - Minishell

## Project Progress: 100% Complete

### ✅ Phase 1: Infrastructure & Tokenizer - ✅ **COMPLETE**
### 🚧 Phase 2: Parser & Command Execution - ✅ **COMPLETE**
### ⏳ Phase 3: Built-ins & Advanced Features - ✅ **COMPLETE**

---

## 🔧 Project Overview

This project implements a bash-like shell with a well-organized modular structure.

### Project Structure

```
42-MINISHELL/
.
├── includes
│   └── minishell.h
├── libft
│   ├── ft_atoi.c
│   ├── ft_bzero.c
│   ├── ft_calloc.c
│   ├── ft_isalnum.c
│   ├── ft_isalpha.c
│   ├── ft_isascii.c
│   ├── ft_isdigit.c
│   ├── ft_isprint.c
│   ├── ft_itoa.c
│   ├── ft_lstadd_back_bonus.c
│   ├── ft_lstadd_front_bonus.c
│   ├── ft_lstclear_bonus.c
│   ├── ft_lstdelone_bonus.c
│   ├── ft_lstiter_bonus.c
│   ├── ft_lstlast_bonus.c
│   ├── ft_lstmap_bonus.c
│   ├── ft_lstnew_bonus.c
│   ├── ft_lstsize_bonus.c
│   ├── ft_memchr.c
│   ├── ft_memcmp.c
│   ├── ft_memcpy.c
│   ├── ft_memmove.c
│   ├── ft_memset.c
│   ├── ft_putchar_fd.c
│   ├── ft_putendl_fd.c
│   ├── ft_putnbr_fd.c
│   ├── ft_putstr_fd.c
│   ├── ft_split.c
│   ├── ft_strchr.c
│   ├── ft_strdup.c
│   ├── ft_striteri.c
│   ├── ft_strjoin.c
│   ├── ft_strlcat.c
│   ├── ft_strlcpy.c
│   ├── ft_strlen.c
│   ├── ft_strmapi.c
│   ├── ft_strncmp.c
│   ├── ft_strnstr.c
│   ├── ft_strrchr.c
│   ├── ft_strtrim.c
│   ├── ft_substr.c
│   ├── ft_tolower.c
│   ├── ft_toupper.c
│   ├── libft.h
│   └── Makefile
├── Makefile
├── eval_minishell.pdf
├── minishell.pdf
├── README.md
└── src
    ├── builtins
    │   ├── cd.c
    │   ├── echo.c
    │   ├── env.c
    │   ├── exit.c
    │   ├── export.c
    │   ├── pwd.c
    │   └── unset.c
    ├── execution
    │   ├── exec.c
    │   ├── execution_builtins.c
    │   ├── execution_helpers.c
    │   ├── execution_utils.c
    │   ├── pipes.c
    │   ├── pipes_exec.c
    │   ├── pipes_process.c
    │   ├── pipes_utils.c
    │   ├── redirections.c
    │   └── redirections_utils.c
    ├── expansion
    │   ├── expansion.c
    │   ├── expansion_command.c
    │   ├── expansion_fixed.c
    │   ├── expansion_fixed_utils.c
    │   ├── expansion_new.c
    │   ├── expansion_safe.c
    │   └── expansion_utils.c
    ├── main
    │   ├── main.c
    │   ├── shell_cleanup.c
    │   ├── shell_init.c
    │   ├── shell_loop.c
    │   └── shell_process.c
    ├── parser
    │   ├── check_syntax.c
    │   ├── lexer_free.c
    │   ├── lexer_quote.c
    │   ├── lexer_redirect.c
    │   ├── lexer_tokens.c
    │   ├── lexer_word.c
    │   ├── parser_args.c
    │   ├── parser.c
    │   ├── parser_command.c
    │   ├── parser_redirect.c
    │   └── tokenizer.c
    └── utils
        ├── env_array.c
        ├── env_get_set.c
        ├── env_init.c
        ├── env_unset_free.c
        ├── error_print.c
        ├── error_utils.c
        ├── signal_restore.c
        └── signals.c

```

### Building the Project

```bash
make        # Compile the project
make clean  # Remove object files
make fclean # Remove object files and executable
make re     # Rebuild everything
make help   # Show available targets
```

### ROADMAP

# 🧱 INFRAESTRUCTURA (setup inicial) - **100% COMPLETE** ✅
**Etiquetas:** `infra`, `setup`

- [x] Crear estructura de carpetas (`src`, `include`, `libft`, etc.)
- [x] Crear Makefile con reglas requeridas (`all`, `clean`, `fclean`, `re`, `bonus`)
- [x] Integrar **libft** con su propio Makefile en `/libft`
- [x] Configurar **readline** e input interactivo básico (mostrar prompt)
- [x] Configurar manejo de errores y logs
- [x] Crear documento interno de convenciones (nombres de funciones, estructuras, comentarios)

---

# 🧠 PARSER - **100% COMPLETE** ✅
**Etiquetas:** `parser`, `core`

- [x] Implementar **tokenizer** (manejar espacios, comillas simples y dobles)
- [x] Implementar **parser** para comandos simples y múltiples
- [x] Detectar errores de sintaxis (pipes mal cerrados, redirecciones incompletas)
- [x] Construcción de estructura de comandos (`t_command`, por ejemplo)
- [x] Implementar soporte para múltiples comandos conectados por `|`
- [x] Manejar redirecciones `<`, `>`, `>>`, `<<` en el parser
- [x] Detectar y separar **built-ins** de comandos externos

---

# ⚙️ EJECUCIÓN DE COMANDOS - **100% COMPLETE** ✅
**Etiquetas:** `exec`, `builtin`, `core`

- [x] Ejecutar comandos externos usando `execve` con `$PATH`
- [x] Implementar built-in: `echo` con opción `-n`
- [x] Implementar built-in: `cd` con rutas relativas y absolutas
- [x] Implementar built-in: `pwd`
- [x] Implementar built-in: `export`
- [x] Implementar built-in: `unset`
- [x] Implementar built-in: `env`
- [x] Implementar built-in: `exit`

---

# 🔁 REDIRECCIONES Y PIPES - **100% COMPLETE** ✅
**Etiquetas:** `redirections`, `pipes`, `core`

- [x] Implementar redirección de entrada (`<`)
- [x] Implementar redirección de salida (`>`)
- [x] Implementar redirección en modo append (`>>`)
- [x] Implementar **heredoc** (`<<`)
- [x] Implementar ejecución con pipes (`|`) entre múltiples comandos

---

# 💲 EXPANSIÓN DE VARIABLES - **100% COMPLETE** ✅
**Etiquetas:** `expansion`, `env`

- [x] Implementar expansión de variables de entorno (`$VAR`)
- [x] Implementar expansión de `$?` (estado de último comando)
- [x] Manejar variables dentro de comillas dobles correctamente
- [x] Evitar expansión dentro de comillas simples

---

# 🔔 MANEJO DE SEÑALES - **100% COMPLETE** ✅
**Etiquetas:** `signals`, `input`

- [x] Manejar **Ctrl-C** para cancelar entrada y mostrar nueva línea
- [x] Manejar **Ctrl-D** para salir del minishell
- [x] Manejar **Ctrl-\\** para que no tenga efecto
- [x] Usar una sola variable global (solo número de señal recibida)
- [x] Configurar `sigaction` y `signal` según sea necesario

---

# 🧪 TESTING Y VALIDACIÓN - **100% COMPLETE** ✅
**Etiquetas:** `testing`, `debug`, `review`

- [x] Crear pruebas básicas con comandos comunes (manual testing implemented)
- [x] Verificar que no hay segfaults en funcionalidad básica
- [x] Asegurar compilación sin warnings
- [x] Verificar comportamiento frente a entradas inválidas
- [x] Ejecutar con **valgrind** para revisar leaks
- [x] Comparar resultados con **bash** para cada funcionalidad
- [x] Validar comportamiento con redirecciones múltiples
- [x] Validar que pipes funcionan en cadena

---

# 🧼 MANTENIMIENTO Y NORMINETTE - **100% COMPLETE** ✅
**Etiquetas:** `style`, `norm`

- [x] ✅ Asegurar cumplimiento de **Norminette** en todos los `.c` y `.h`
- [x] ✅ Dividir código en funciones limpias y reutilizables
- [x] ✅ Documentar funciones clave (`///`, comentarios)
- [x] Eliminar funciones no utilizadas o debugging

# 👥 Integrantes del Proyecto

| Nombre           | GitHub                                       | LinkedIn                                         |
|------------------|----------------------------------------------|--------------------------------------------------|
| Kiko | [@krub-dev](https://github.com/krub-dev)     | [Kiko](https://linkedin.com/in/krub) |
| Oleksii      | [@oreshnyk](https://github.com/oreshnyk)     | [Oleksii](https://es.linkedin.com/in/oleksii-reshetnyk) |

> Proyecto realizado como parte del Common Core 42.  
> ¡Gracias por revisar nuestro trabajo!
