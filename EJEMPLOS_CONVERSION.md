# Ejemplos: Conversión Automática de Tipos Int ↔ Bool

## Cambios en el Comportamiento

### 1. Operadores Lógicos (AND, OR)

#### ANTES (Rechazado)
```cpp
int a = 5;
int b = 10;
bool result = a && b;  // ❌ ERROR: operandos no booleanos
```

#### DESPUÉS (Aceptado)
```cpp
int a = 5;
int b = 10;
bool result = a && b;  // ✓ OK: 5 se convierte a true, 10 se convierte a true
                       // result = true
```

---

### 2. Operador NOT (!)

#### ANTES (Rechazado)
```cpp
int x = 42;
bool negated = !x;     // ❌ ERROR: operando no booleano
```

#### DESPUÉS (Aceptado)
```cpp
int x = 42;
bool negated = !x;     // ✓ OK: 42 se convierte a true, !true = false
                       // negated = false

int y = 0;
bool negated2 = !y;    // ✓ OK: 0 se convierte a false, !false = true
                       // negated2 = true
```

---

### 3. Comparaciones (Operadores Relacionales)

#### ANTES (Rechazado)
```cpp
int x = 5;
bool flag = true;
bool result = x == flag;  // ❌ ERROR: tipos diferentes
```

#### DESPUÉS (Aceptado)
```cpp
int x = 5;
bool flag = true;
bool result = x == flag;  // ✓ OK: 5 se convierte a true, true == true = true
                          // result = true
```

---

### 4. Asignaciones (Operador =)

#### ANTES (Rechazado)
```cpp
bool flag = 0;      // ❌ ERROR: asignación de int a bool
bool flag2 = 1;     // ❌ ERROR: asignación de int a bool
```

#### DESPUÉS (Aceptado)
```cpp
bool flag = 0;      // ✓ OK: 0 se convierte a false
bool flag2 = 1;     // ✓ OK: 1 se convierte a true
bool flag3 = 42;    // ✓ OK: 42 se convierte a true
```

---

## Regla de Conversión

### Int → Bool
| Valor Int | Valor Bool |
|-----------|-----------|
| 0         | false     |
| 1         | true      |
| 2         | true      |
| 5         | true      |
| -1        | true      |
| -100      | true      |
| Cualquier ≠ 0 | true |

### Bool → Int (cuando sea necesario)
| Valor Bool | Valor Int |
|-----------|-----------|
| false     | 0         |
| true      | 1         |

---

## Casos de Uso Comunes

### Programa Antes (No compilaba)
```cpp
int main()
{
  int count;
  int limit;
  bool continue_loop;
  
  count = 0;
  limit = 10;
  
  // Esto NO funcionaba antes:
  if (count && limit) {     // ❌ ERROR
    continue_loop = count < limit;
  }
  
  while (count) {           // ❌ ERROR: operando no booleano
    count = count + 1;
  }
}
```

### Programa Ahora (Compila correctamente)
```cpp
int main()
{
  int count;
  int limit;
  bool continue_loop;
  
  count = 0;
  limit = 10;
  
  // Ahora funciona:
  if (count && limit) {     // ✓ OK: 0 se convierte a false, 10 se convierte a true
    continue_loop = count < limit;
  }
  
  while (count) {           // ✓ OK: 0 se convierte a false, bucle no se ejecuta
    count = count + 1;
  }
}
```

---

## Ventajas de Esta Modificación

1. **Compatibilidad**: Facilita la migración de código desde lenguajes como C
2. **Flexibilidad**: Permite usar valores numéricos en contextos booleanos de forma natural
3. **Semántica Clara**: 0 siempre es false, cualquier otro número es true
4. **Menos Errores**: Reduce errores de tipo innecesarios en operaciones comunes

---

## Notas Importantes

- Los operadores aritméticos (+ - * / %) NO permiten conversiones automáticas
  - `result = 5 + true;` seguirá siendo un error
  - Solo se permiten conversiones en contextos booleanos (lógicos, comparaciones)

- Las comparaciones pueden mezclar int y bool:
  - `5 == true` es válido (5 se convierte a true)
  - `0 != true` es válido (0 se convierte a false)
  - `10 > false` es válido (false se convierte a 0)
