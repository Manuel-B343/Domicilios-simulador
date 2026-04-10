#include <stdio.h>
#include <string.h>

// =============================================
//   SISTEMA DE DOMICILIOS - Lenguajes de Prog I
// =============================================

#define MAX_CARRITO 20
#define NUM_PRODUCTOS 6

// Estructuras
typedef struct {
    int id;
    char nombre[50];
    float precio;
} Producto;

typedef struct {
    Producto producto;
    int cantidad;
} ItemCarrito;

// Catalogo de productos
Producto catalogo[NUM_PRODUCTOS] = {
    {1, "Hamburguesa Clasica",  12500.0},
    {2, "Pizza Pepperoni",      25000.0},
    {3, "Perro Caliente",        8000.0},
    {4, "Coca-Cola 350ml",       4500.0},
    {5, "Papas Fritas",          7000.0},
    {6, "Helado de Vainilla",    6000.0}
};

// Carrito global
ItemCarrito carrito[MAX_CARRITO];
int numItems = 0;

// ---- Funciones ----

void mostrarMenu() {
    printf("\n╔══════════════════════════════════╗\n");
    printf("║      🛵  DOMICILIOS EXPRESS       ║\n");
    printf("╠══════════════════════════════════╣\n");
    printf("║  1. Ver menu de productos        ║\n");
    printf("║  2. Agregar producto al carrito  ║\n");
    printf("║  3. Ver carrito y total          ║\n");
    printf("║  4. Confirmar pedido             ║\n");
    printf("║  5. Salir                        ║\n");
    printf("╚══════════════════════════════════╝\n");
    printf("Seleccione una opcion: ");
}

void verProductos() {
    printf("\n╔══════════════════════════════════════════╗\n");
    printf("║            MENU DE PRODUCTOS             ║\n");
    printf("╠═══╦══════════════════════════╦═══════════╣\n");
    printf("║ # ║ Producto                 ║   Precio  ║\n");
    printf("╠═══╬══════════════════════════╬═══════════╣\n");
    for (int i = 0; i < NUM_PRODUCTOS; i++) {
        printf("║ %d ║ %-24s ║ $%8.0f ║\n",
               catalogo[i].id,
               catalogo[i].nombre,
               catalogo[i].precio);
    }
    printf("╚═══╩══════════════════════════╩═══════════╝\n");
}

void agregarAlCarrito() {
    if (numItems >= MAX_CARRITO) {
        printf("\n⚠ El carrito esta lleno.\n");
        return;
    }

    verProductos();
    int id, cantidad;

    printf("\nIngrese el ID del producto: ");
    scanf("%d", &id);

    // Validar existencia del producto
    int encontrado = -1;
    for (int i = 0; i < NUM_PRODUCTOS; i++) {
        if (catalogo[i].id == id) {
            encontrado = i;
            break;
        }
    }

    if (encontrado == -1) {
        printf("⚠ Producto no encontrado.\n");
        return;
    }

    // Validar cantidad > 0
    do {
        printf("Ingrese la cantidad: ");
        scanf("%d", &cantidad);
        if (cantidad <= 0)
            printf("⚠ La cantidad debe ser mayor a 0.\n");
    } while (cantidad <= 0);

    // Verificar si ya esta en el carrito
    int yaExiste = 0;
    for (int i = 0; i < numItems; i++) {
        if (carrito[i].producto.id == id) {
            carrito[i].cantidad += cantidad;
            yaExiste = 1;
            break;
        }
    }

    if (!yaExiste) {
        carrito[numItems].producto = catalogo[encontrado];
        carrito[numItems].cantidad = cantidad;
        numItems++;
    }

    printf("✓ '%s' agregado al carrito.\n", catalogo[encontrado].nombre);
}

void verCarrito() {
    if (numItems == 0) {
        printf("\n🛒 El carrito esta vacio.\n");
        return;
    }

    float subtotal = 0;
    printf("\n╔══════════════════════════════════════════════════╗\n");
    printf("║                  TU CARRITO                      ║\n");
    printf("╠══════════════════╦══════════╦═════════╦══════════╣\n");
    printf("║ Producto         ║  Precio  ║  Cant.  ║  Total   ║\n");
    printf("╠══════════════════╬══════════╬═════════╬══════════╣\n");

    for (int i = 0; i < numItems; i++) {
        float total = carrito[i].producto.precio * carrito[i].cantidad;
        subtotal += total;
        printf("║ %-16s ║ %8.0f ║    %2d   ║ %8.0f ║\n",
               carrito[i].producto.nombre,
               carrito[i].producto.precio,
               carrito[i].cantidad,
               total);
    }

    float domicilio = 3500.0;
    float totalFinal = subtotal + domicilio;

    printf("╠══════════════════╩══════════╩═════════╩══════════╣\n");
    printf("║ Subtotal:                              $%8.0f  ║\n", subtotal);
    printf("║ Domicilio:                             $%8.0f  ║\n", domicilio);
    printf("║ TOTAL:                                 $%8.0f  ║\n", totalFinal);
    printf("╚══════════════════════════════════════════════════╝\n");
}

void confirmarPedido() {
    if (numItems == 0) {
        printf("\n⚠ No hay productos en el carrito.\n");
        return;
    }

    verCarrito();

    printf("\n¿Desea confirmar el pedido? (s/n): ");
    char respuesta;
    scanf(" %c", &respuesta);

    if (respuesta == 's' || respuesta == 'S') {
        printf("\n✅ ¡Pedido confirmado! Tiempo estimado: 30-45 min.\n");
        printf("📦 Preparando tu pedido...\n");

        // Simular progreso con for
        printf("Procesando");
        for (int i = 0; i < 5; i++) {
            printf(".");
            fflush(stdout);
        }
        printf(" ¡Listo!\n");

        // Vaciar carrito
        numItems = 0;
    } else {
        printf("Pedido cancelado. Puedes seguir agregando productos.\n");
    }
}

// ---- Main ----

int main() {
    int opcion;

    printf("\n¡Bienvenido a Domicilios Express!\n");

    // Ciclo principal con do...while
    do {
        mostrarMenu();
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                verProductos();
                break;
            case 2:
                agregarAlCarrito();
                break;
            case 3:
                verCarrito();
                break;
            case 4:
                confirmarPedido();
                break;
            case 5:
                printf("\n👋 ¡Hasta pronto! Gracias por usar Domicilios Express.\n");
                break;
            default:
                printf("⚠ Opcion invalida. Intente de nuevo.\n");
        }

    } while (opcion != 5);

    return 0;
}
