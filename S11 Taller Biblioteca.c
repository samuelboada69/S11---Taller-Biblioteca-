#include <stdio.h>
#include <string.h>

#define MAX_LIBROS 10
typedef struct {
    int id;
    char titulo[100];
    char autor[50];
    int anio;
    char estado[20];
    int activo; 
} Libro;

void agregarLibro(Libro biblioteca[], int *contador);
void mostrarLibros(Libro biblioteca[]);
void buscarLibro(Libro biblioteca[]);
void actualizarEstado(Libro biblioteca[]);
void eliminarLibro(Libro biblioteca[]);

int main() {
    Libro biblioteca[MAX_LIBROS];
    int opcion;
    int contador = 0;
    for (int i = 0; i < MAX_LIBROS; i++) {
        biblioteca[i].activo = 0;
    }

    do {
        printf("\n===== MENU BIBLIOTECA =====\n");
        printf("1. Registrar libro\n");
        printf("2. Mostrar libros\n");
        printf("3. Buscar libro (por ID o Titulo)\n");
        printf("4. Cambiar estado de libro\n");
        printf("5. Eliminar libro\n");
        printf("6. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        if (opcion < 1 || opcion > 6) {
        }
        getchar(); 
        switch(opcion) {
            case 1:
                agregarLibro(biblioteca, &contador);
                break;
            case 2:
                mostrarLibros(biblioteca);
                break;
            case 3:
                buscarLibro(biblioteca);
                break;
            case 4:
                actualizarEstado(biblioteca);
                break;
            case 5:
                eliminarLibro(biblioteca);
                break;
            case 6:
                printf("Saliendo del programa...\n");
                break;
            default:
                printf("Opcion invalida.\n");
        }

    } while(opcion != 6);

    return 0;
}

void agregarLibro(Libro biblioteca[], int *contador) {
    if (*contador >= MAX_LIBROS) {
        printf("No se pueden agregar mas libros (llegaste al maximo).\n");
        return;
    }

    Libro nuevo;
    printf("\n=== Registrar Libro ===\n");

    printf("ID del libro (unico): ");
    scanf("%d", &nuevo.id);
    getchar();
    for (int i = 0; i < MAX_LIBROS; i++) {
        if (biblioteca[i].activo == 1 && biblioteca[i].id == nuevo.id) {
            printf("Error: El ID ya existe.\n");
            return;
        }
    }

    printf("Titulo: ");
    fgets(nuevo.titulo, 100, stdin);
    nuevo.titulo[strcspn(nuevo.titulo, "\n")] = 0; 

    printf("Autor: ");
    fgets(nuevo.autor, 50, stdin);
    nuevo.autor[strcspn(nuevo.autor, "\n")] = 0;

    printf("Anio de publicacion: ");
    scanf("%d", &nuevo.anio);
    getchar();

    strcpy(nuevo.estado, "Disponible");
    nuevo.activo = 1;

    biblioteca[*contador] = nuevo;
    (*contador)++;

    printf("Libro agregado exitosamente.\n");
}

void mostrarLibros(Libro biblioteca[]) {
    printf("\n=== Lista de Libros ===\n");
    printf("%-10s %-30s %-20s %-10s %-15s\n", 
           "ID", "Titulo", "Autor", "Anio", "Estado");

    int hayLibros = 0;

    for (int i = 0; i < MAX_LIBROS; i++) {
        if (biblioteca[i].activo == 1) {
            hayLibros = 1;
            printf("%-10d %-30s %-20s %-10d %-15s\n",
                   biblioteca[i].id,
                   biblioteca[i].titulo,
                   biblioteca[i].autor,
                   biblioteca[i].anio,
                   biblioteca[i].estado);
        }
    }

    if (!hayLibros) {
        printf("No hay libros registrados.\n");
    }
}

void buscarLibro(Libro biblioteca[]) {
    int opcion;
    int id;
    char titulo[100];
    int encontrado = 0;

    printf("\nBuscar por:\n1. ID\n2. Titulo\nOpcion: ");
    scanf("%d", &opcion);
    getchar();

    if (opcion == 1) {
        printf("Ingrese ID: ");
        scanf("%d", &id);
        getchar();

        for (int i = 0; i < MAX_LIBROS; i++) {
            if (biblioteca[i].activo == 1 && biblioteca[i].id == id) {
                printf("\nLibro encontrado:\n");
                printf("ID: %d\nTitulo: %s\nAutor: %s\nAnio: %d\nEstado: %s\n",
                    biblioteca[i].id, biblioteca[i].titulo,
                    biblioteca[i].autor, biblioteca[i].anio,
                    biblioteca[i].estado);
                encontrado = 1;
                break; 
            }
        }

    } else if (opcion == 2) {
        printf("Ingrese titulo: ");
        fgets(titulo, 100, stdin);
        titulo[strcspn(titulo, "\n")] = 0;

        for (int i = 0; i < MAX_LIBROS; i++) {
            if (biblioteca[i].activo == 1 && strcmp(biblioteca[i].titulo, titulo) == 0) {
                printf("\nLibro encontrado:\n");
                printf("ID: %d\nTitulo: %s\nAutor: %s\nAnio: %d\nEstado: %s\n",
                    biblioteca[i].id, biblioteca[i].titulo,
                    biblioteca[i].autor, biblioteca[i].anio,
                    biblioteca[i].estado);
                encontrado = 1;
            }
        }

    } else {
        printf("Opcion invalida.\n");
        return;
    }

    if (!encontrado) {
        printf("No se encontro el libro.\n");
    }
}

void actualizarEstado(Libro biblioteca[]) {
    int id;
    int encontrado = 0;

    printf("Ingrese ID del libro: ");
    scanf("%d", &id);
    getchar();

    for (int i = 0; i < MAX_LIBROS; i++) {
        if (biblioteca[i].activo == 1 && biblioteca[i].id == id) {
            if (strcmp(biblioteca[i].estado, "Disponible") == 0) {
                strcpy(biblioteca[i].estado, "Prestado");
            } else {
                strcpy(biblioteca[i].estado, "Disponible");
            }
            printf("Estado actualizado.\n");
            encontrado = 1;
            break;
        }
    }

    if (!encontrado) {
        printf("No se encontro el libro con ese ID.\n");
    }
}

void eliminarLibro(Libro biblioteca[]) {
    int id;
    int encontrado = 0;

    printf("Ingrese ID del libro a eliminar: ");
    scanf("%d", &id);
    getchar();

    for (int i = 0; i < MAX_LIBROS; i++) {
        if (biblioteca[i].activo == 1 && biblioteca[i].id == id) {
            biblioteca[i].activo = 0;
            printf("Libro eliminado logicamente.\n");
            encontrado = 1;
            break;
        }
    }

    if (!encontrado) {
        printf("No se encontro el libro.\n");
    }
}
