# Domicilios APP —

Aplicación de consola desarrollada en C que simula un flujo básico de domicilios con menú interactivo.

## Descripción

El programa permite al usuario navegar un catálogo de productos, armar un carrito de compras, ver el resumen con el total y confirmar su pedido, todo desde la terminal.

## Funcionalidades

- Ver menú de 6 productos (id, nombre, precio)
- Agregar productos al carrito con validación de existencia y cantidad
- Ver carrito con subtotal + costo de domicilio
- Confirmar o cancelar el pedido
- Salir del sistema

## Estructuras de control utilizadas

| Estructura | Uso |
|---|---|
| `switch` | Navegación del menú principal |
| `if / else` | Validar producto existente y duplicados en carrito |
| `do...while` | Ciclo principal del programa y validación de cantidad |
| `for` | Recorrer catálogo, carrito y animación de procesamiento |

## Compilación y ejecución

**Requisitos:** GCC instalado

```bash
gcc main.c -o domicilios
./domicilios
```

## Estructura del proyecto

```
/
├── main.c       # Código fuente principal
└── README.md    # Este archivo
```
