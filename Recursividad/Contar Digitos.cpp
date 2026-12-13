/* int contarDigitos(int n). Debe retornar la cantidad de dígitos que componen el número entero ingresado.
Si el número es negativo entonces se debe trabajar con su valor absoluto
*/

#include<iostream>
#include<cstdlib>  // Librería para usar valor absoluto

using namespace std;

int contarDigitos(int);

int main(){
	
	int n = 12345;
	
	cout<<"El numero "<<n<<" tiene "<<contarDigitos(n)<<" digitos"<<endl;
	
	return 0;
}

int contarDigitos(int n){
	
	// Hacemos validación absoluta (Que bien suena)
	if(n < 0) n = abs(n);
	
	// La estrategia es reducir el número hasta que quede un dígito y vamos a ir dividiendo
	// Caso base: Solo queda un dígito
	if(n < 10){
		return 1;
	}
	
	return contarDigitos(n/10) + 1;
}