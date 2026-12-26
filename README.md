# malloc

Réimplémentation des fonctions `malloc`, `free` et `realloc` en C, avec gestion des threads et optimisation mémoire par zones.

---

## Prérequis pédagogiques

Avant de se lancer dans ce projet, il est conseillé de maîtriser les notions suivantes :

### Mémoire & système
- **`mmap` / `munmap`** — allocation de mémoire via le kernel, sans passer par la libc
- **Pages mémoire** — comprendre qu'une page = 4096 bytes sur x86_64, et que `mmap` travaille par multiples de pages
- **Alignement mémoire** — pourquoi les adresses doivent être des multiples de 16 sur x86_64, et comment arrondir avec `(size + 15) & ~15`
- **`getpagesize()`** — récupérer la taille d'une page au runtime
- **Minor page faults** — comprendre la lazy allocation du kernel (une page mmapée n'est réellement chargée qu'au premier accès)

### Structures de données
- **Listes doublement chaînées** — les blocs et segments sont organisés en listes avec `next` et `prev`
- **Gestion de headers** — chaque bloc alloué est précédé d'un `t_block` qui stocke sa taille et son état

### Concepts malloc
- **Zones TINY / SMALL / LARGE** — préallocation par type de taille pour éviter un `mmap` par allocation
- **Split de blocs** — diviser un grand bloc libre en deux pour économiser la mémoire
- **Coalescing (merge)** — fusionner les blocs libres adjacents pour éviter la fragmentation
- **Alignement des pointeurs retournés** — `malloc` doit toujours retourner une adresse multiple de 16

### Threads
- **`pthread_mutex_t`** — protéger les structures partagées contre les race conditions
- **`PTHREAD_MUTEX_INITIALIZER`** — initialiser un mutex statiquement sans appeler `malloc`

---

## Prérequis pour compiler

### Dépendances
- `gcc` ou `clang`
- `make`
- `pthread` (généralement inclus dans la libc)

### Vérifier les dépendances
```bash
gcc --version
make --version
```

### Compiler la lib
```bash
make
# génère libft_malloc.so
```

### Nettoyer
```bash
make clean   # supprime les .o
make fclean  # supprime les .o et la lib
make re      # recompile tout
```

---

## Utilisation

### En `LD_PRELOAD` — remplacer le malloc système
```bash
LD_PRELOAD=./libft_malloc.so ./mon_programme
LD_PRELOAD=./libft_malloc.so ls
LD_PRELOAD=./libft_malloc.so /usr/bin/time -v ./mon_programme
```

### En linkage direct
```c
#include "inc/zone.h"

int main(void) {
    char *str = malloc(64);
    strcpy(str, "hello");
    free(str);
    return 0;
}
```
```bash
gcc main.c -L. -lft_malloc -o mon_programme
./mon_programme
```

### Afficher les allocations en cours
```c
show_alloc_mem();
```
```
TINY : 0x7f8b4c000
0x7f8b4c060 - 0x7f8b4c0A0 : 64 bytes
SMALL : 0x7f8b5c000
0x7f8b5c080 - 0x7f8b5c480 : 1024 bytes
Total : 1088 bytes
```

### Tester les performances mémoire
```bash
/usr/bin/time -v ./mon_programme 2>&1 | grep "page faults"
# Minor page faults = pages réellement touchées
# pages malloc = total - pages système de base (~68)
```

---

## Architecture

```
malloc/
├── inc/
│   ├── zone.h              # structs t_block, t_segment, t_zone
│   └── allocation_sizes.h  # defines TINY, SMALL, macros IS_TINY etc.
├── src/
│   ├── malloc.c            # malloc() + manage_tiny/small/large
│   ├── free.c              # free() + merge_block + remove_segment
│   ├── realloc.c           # realloc()
│   ├── segment.c           # create_new_segment, add_new_segment
│   ├── block.c             # split_block, find_valid_block, can_split
│   ├── zone.c              # get_zone(), get_mutex()
│   └── show_alloc_mem.c    # affichage debug
└── Makefile
```

### Zones mémoire
| Zone  | Taille max | Segment préalloué | Blocs par segment |
|-------|-----------|-------------------|-------------------|
| TINY  | 128 bytes  | 4 pages (16KB)    | ~100 blocs        |
| SMALL | 1048 bytes | 265 pages (1MB)   | ~100 blocs        |
| LARGE | illimité   | 1 segment/alloc   | 1 bloc            |

---

## Ressources

### Documentation officielle
- [man mmap](https://man7.org/linux/man-pages/man2/mmap.2.html) — `mmap`, `munmap`, `MAP_ANONYMOUS`
- [man malloc](https://man7.org/linux/man-pages/man3/malloc.3.html) — comportement attendu
- [man getpagesize](https://man7.org/linux/man-pages/man2/getpagesize.2.html)
- [man pthread_mutex_init](https://man7.org/linux/man-pages/man3/pthread_mutex_init.3p.html)

### Articles & tutoriels
- [Writing a Memory Allocator — Dmitry Soshnikov](http://dmitrysoshnikov.com/compilers/writing-a-memory-allocator/) — excellent tutoriel pas à pas
- [malloc internals — glibc wiki](https://sourceware.org/glibc/wiki/MallocInternals) — comment fonctionne le vrai malloc
- [Memory Alignment — Andrei Alexandrescu](https://eel.is/c++draft/basic.align) — pourquoi aligner sur 16
- [Understanding page faults](https://www.kernel.org/doc/html/latest/admin-guide/mm/concepts.html) — minor vs major page faults

### Outils de debug
- `valgrind --tool=memcheck` — détecter les fuites et accès invalides
- `/usr/bin/time -v` — compter les pages utilisées
- `LD_PRELOAD` — substituer dynamiquement le malloc système

---

