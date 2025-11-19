/* Prueba de conversión automática entre int y bool
   Demuestra que 0 se convierte a false y 
   cualquier otro valor se convierte a true */

int main()
{
  // variables
  int a;
  int b;
  bool flag;
  bool result;

  // Asignaciones básicas
  a = 0;
  b = 42;

  // Conversión de int a bool en asignación
  // 0 se convierte a false
  flag = 0;
  
  // Cualquier otro valor se convierte a true
  flag = 1;
  flag = 5;
  flag = -10;

  // Conversión en operadores lógicos
  // Los operandos int se convierten a bool
  result = 1 && 1;      // true && true
  result = 0 && 1;      // false && true
  result = 42 || 0;     // true || false
  result = 0 || 0;      // false || false

  // Conversión en operador unario NOT
  result = !0;          // !false = true
  result = !1;          // !true = false
  result = !5;          // !true = false

  // Conversión en comparaciones
  result = 0 < 5;       // 0 < 5 = true
  result = 10 == 10;    // 10 == 10 = true
  result = 0 != 1;      // 0 != 1 = true

  // Combinaciones complejas
  result = (a || b) && 1;      // (false || true) && true
  result = !(a && (b > 5));    // !(false && true)
}
