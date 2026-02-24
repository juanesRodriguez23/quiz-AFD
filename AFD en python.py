import re

class AnalizadorLexico:
    def __init__(self):
        # Definición de tokens
        self.tokens = {
            'SUMA': r'\+',           # Token para suma
            'INCREMENTO': r'\+\+',    # Token para incremento
            'ID': r'[A-Z][a-z0-9]*'   # Token para identificadores
        }
        
    def analizar(self, archivo_entrada):
        try:
            with open(archivo_entrada, 'r', encoding='utf-8') as file:
                contenido = file.read()
            
            print("="*50)
            print("ANÁLISIS LÉXICO - RESULTADOS")
            print("="*50)
            
            # Dividir el contenido en tokens potenciales
            palabras = self._tokenizar_entrada(contenido)
            
            resultados = []
            for palabra in palabras:
                if palabra.strip():  # Ignorar espacios vacíos
                    token_encontrado = self._reconocer_token(palabra)
                    resultados.append((palabra, token_encontrado))
                    
                    # Mostrar resultado
                    estado = "✓ ACEPTADO" if token_encontrado else "✗ NO ACEPTADO"
                    tipo = f"({token_encontrado})" if token_encontrado else ""
                    print(f"{estado:12} {tipo:15} → '{palabra}'")
            
            print("="*50)
            return resultados
            
        except FileNotFoundError:
            print(f"Error: No se pudo encontrar el archivo '{archivo_entrada}'")
            return None
        except Exception as e:
            print(f"Error al leer el archivo: {e}")
            return None
    
    def _tokenizar_entrada(self, contenido):
        """Divide el contenido en tokens considerando operadores"""
        tokens = []
        palabra_actual = ""
        
        i = 0
        while i < len(contenido):
            char = contenido[i]
            
            # Manejar operadores ++ y +
            if char == '+':
                if i + 1 < len(contenido) and contenido[i + 1] == '+':
                    if palabra_actual:
                        tokens.append(palabra_actual)
                        palabra_actual = ""
                    tokens.append('++')
                    i += 2
                else:
                    if palabra_actual:
                        tokens.append(palabra_actual)
                        palabra_actual = ""
                    tokens.append('+')
                    i += 1
            # Manejar espacios y saltos de línea
            elif char.isspace():
                if palabra_actual:
                    tokens.append(palabra_actual)
                    palabra_actual = ""
                i += 1
            else:
                palabra_actual += char
                i += 1
        
        # Agregar la última palabra si existe
        if palabra_actual:
            tokens.append(palabra_actual)
        
        return tokens
    
    def _reconocer_token(self, palabra):
        """Reconoce el tipo de token usando AFD"""
        # Verificar primero el token de incremento (++)
        if palabra == '++':
            return 'INCREMENTO'
        
        # Verificar token de suma (+)
        if palabra == '+':
            return 'SUMA'
        
        # Verificar identificador [A-Z][a-z0-9]*
        if re.match(r'^[A-Z][a-z0-9]*$', palabra):
            return 'ID'
        
        return None


# Función principal
def main():
    print("ANALIZADOR LÉXICO - AFD")
    print("Tokens reconocidos:")
    print("  +  → SUMA")
    print("  ++ → INCREMENTO")
    print("  [A-Z][a-z0-9]* → ID")
    print()
    
    archivo = input("Ingrese el nombre del archivo de entrada (ej: entrada.txt): ")
    
    analizador = AnalizadorLexico()
    analizador.analizar(archivo)


if __name__ == "__main__":
    # Crear un archivo de ejemplo si no existe
    try:
        with open('entrada.txt', 'x', encoding='utf-8') as f:
            f.write("Variable1 + ++ OtraVar99 ++\n")
            f.write("x + 123 ++ NoValido +")
    except FileExistsError:
        pass
    
    main()