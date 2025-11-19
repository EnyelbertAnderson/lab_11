# Conversión Automática de Tipos: Int ↔ Bool

## Cambios Realizados

El proyecto AST (Abstract Syntax Tree) ha sido modificado para realizar conversiones automáticas entre valores enteros y booleanos, implementando la siguiente regla de conversión:

- **0** se convierte a **false**
- **Cualquier otro valor** se convierte a **true**

## Implementación

### 1. Función Auxiliar `canConvertType()`

Se agregó una función auxiliar en `ast.h` y `ast.cpp` que verifica si una conversión automática entre tipos es válida:

```cpp
bool canConvertType(int fromType, int toType);
```

Esta función permite conversiones en los siguientes casos:
- Si los tipos son idénticos (sin conversión)
- Entre `INT` y `BOOL` (en ambas direcciones)

### 2. Modificaciones en Verificaciones de Tipos

Se actualizaron los verificadores de tipos en los constructores de las siguientes estructuras para utilizar la función `canConvertType()`:

#### **Logical** (Operadores && y ||)
- **Antes**: Requería que ambos operandos fueran `bool`
- **Después**: Permite operandos `int` que se convierten automáticamente a `bool`
- Ejemplo: `result = 1 && 0;` ahora es válido

#### **Relational** (Operadores ==, !=, <, >, <=, >=)
- **Antes**: Requería que ambos operandos fueran del mismo tipo
- **Después**: Permite comparar `int` con `bool` (conversión automática)
- Ejemplo: `result = 5 == true;` ahora es válido

#### **UnaryExpr** (Operador !)
- **Antes**: Requería que el operando fuera `bool`
- **Después**: Permite operandos `int` que se convierten a `bool`
- Ejemplo: `result = !42;` ahora es válido (equivalente a `result = !true;`)

#### **Assign** (Operador =)
- **Antes**: Requería que ambos lados de la asignación fueran del mismo tipo
- **Después**: Permite asignar valores `int` a variables `bool` y viceversa
- Ejemplo: `bool flag = 0;` ahora es válido

## Ejemplos de Uso

### Conversiones en Asignaciones
```cpp
bool flag = 0;     // 0 se convierte a false
bool flag = 1;     // 1 se convierte a true
bool flag = 42;    // 42 se convierte a true
```

### Conversiones en Operadores Lógicos
```cpp
result = 1 && 0;        // true && false = false
result = 42 || 0;       // true || false = true
result = !0;            // !false = true
```

### Conversiones en Comparaciones
```cpp
result = 0 < 5;         // Válido: comparación entre int y int
result = 1 == true;     // Válido: 1 se convierte a true para la comparación
```

## Comportamiento en Tiempo de Ejecución

Aunque este proyecto es un compilador/analizador de sintaxis, la conversión sigue estas reglas semánticas:

- **Conversión de int a bool**:
  - 0 → false
  - Cualquier otro valor → true

- **Conversión de bool a int** (en contextos donde se requiera):
  - false → 0
  - true → 1

## Archivos Modificados

1. **ast.h**: Se agregó la declaración de `canConvertType()`
2. **ast.cpp**: Se implementó `canConvertType()` y se modificaron los constructores de:
   - `Logical`
   - `Relational`
   - `UnaryExpr`
   - `Assign`

## Archivos de Prueba

Se incluye un archivo de prueba `teste_conversion.cpp` que demuestra los diferentes escenarios de conversión automática:

- Asignaciones de int a bool
- Operadores lógicos con operandos int
- Operador unario NOT con operandos int
- Comparaciones mixtas
- Combinaciones complejas de operaciones

Este archivo puede ser utilizado para verificar que el compilador acepta todas estas conversiones sin errores de tipo.
