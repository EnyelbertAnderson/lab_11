# Proyecto AST - Conversión Automática Int ↔ Bool

## Cómo Ejecutar

### Opción 1: Script automático (Recomendado)

En Windows PowerShell o CMD:

```bash
cd c:\Ast
.\compilar_ejecutar.bat
```

Esto compilará el proyecto y ejecutará la prueba de conversión automáticamente.

### Opción 2: Con archivo específico

```bash
.\compilar_ejecutar.bat Testes\teste1.cpp
```

### Opción 3: Compilar y ejecutar manualmente

```bash
# Compilar
g++ -o traductor traductor.cpp ast.cpp checker.cpp error.cpp lexer.cpp parser.cpp symtable.cpp -std=c++17

# Ejecutar con archivo de prueba
.\traductor Testes\teste_conversion.cpp

# O ejecutar con otro archivo
.\traductor Testes\teste1.cpp
```

## Archivos de Prueba

- **teste_conversion.cpp**: Demuestra todas las conversiones automáticas (int ↔ bool)
- **teste1.cpp**: Prueba original del proyecto
- **teste2.cpp**: Otra prueba original

## Estructura del Proyecto

```
c:\Ast\
├── ast.h, ast.cpp           ← Definiciones de nodos AST (MODIFICADO)
├── checker.h, checker.cpp    ← Verificador de sintaxis
├── error.h, error.cpp        ← Manejo de errores
├── lexer.h, lexer.cpp        ← Analizador léxico
├── parser.h, parser.cpp      ← Analizador sintáctico
├── symtable.h, symtable.cpp  ← Tabla de símbolos
├── traductor.cpp             ← Programa principal
├── traductor.exe             ← Ejecutable compilado
├── compilar_ejecutar.bat     ← Script de compilación
├── CONVERSION_TIPOS.md       ← Documentación de cambios
├── EJEMPLOS_CONVERSION.md    ← Ejemplos antes/después
└── Testes/
    ├── teste1.cpp
    ├── teste2.cpp
    └── teste_conversion.cpp   ← Nueva prueba
```

## Cambios Realizados

Se modificó el compilador AST para permitir **conversiones automáticas entre `int` y `bool`**:

- **0** → **false**
- **Cualquier otro valor** → **true**

### Operaciones que ahora permiten conversión:

✅ Operadores lógicos (&&, ||): `1 && 0`  
✅ Operador unario (!): `!42`  
✅ Comparadores (==, !=, <, >, <=, >=): `5 == true`  
✅ Asignaciones (=): `bool flag = 0;`

## Ejemplo de Uso

```cpp
int main()
{
  int a = 0;
  int b = 42;
  bool result;

  // Asignación de int a bool
  result = 0;           // Ahora válido: 0 → false
  
  // Operadores lógicos con int
  result = a && b;      // Ahora válido: false && true = false
  result = 1 || 0;      // Ahora válido: true || false = true
  
  // Operador NOT con int
  result = !a;          // Ahora válido: !false = true
  result = !b;          // Ahora válido: !true = false
  
  // Comparaciones mixtas
  result = a == 0;      // Ahora válido
  result = b > 0;       // Ahora válido
}
```

## Salida del Programa

Al ejecutar, el programa muestra el Árbol de Sintaxis Abstracta (AST) del código analizado:

```
<SEQ> <ASSIGN> a = 0 </ASSIGN>
<SEQ> <ASSIGN> b = 42 </ASSIGN>
<SEQ> <ASSIGN> result = <LOG> 0 && 1 </LOG> </ASSIGN>
...
</SEQ> </SEQ> </SEQ>
```

## Requisitos

- Compilador G++ compatible con C++17
- Windows (para usar el script .bat)

## Documentación Adicional

- Ver `CONVERSION_TIPOS.md` para detalles técnicos
- Ver `EJEMPLOS_CONVERSION.md` para más ejemplos
