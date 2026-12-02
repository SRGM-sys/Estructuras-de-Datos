/*
public boolean esPotenciaDeDos: Recibe un número entero y retorna True si éste es una potencia de dos, o false 
en caso contrario. Un número entero n es potencia de dos si existe un entero x tal que n == 2^x. 
Por ejemplo, para n = 16 deberetornar true (ya que 2^4 = 16) y para n = 6 debe retornar false.
*/

#include<iostream>

using namespace std;

bool esPotenciaDeDos(int);

int main(){
	
	int n1 = 12;
	int n2 = 256;
	
	cout<<boolalpha;
	cout<<n1<<" es multiplo de 2: "<<esPotenciaDeDos(n1)<<endl; 
	cout<<n2<<" es multiplo de 2: "<<esPotenciaDeDos(n2)<<endl; 
	
	return 0;
}

bool esPotenciaDeDos(int n){
	if(n <= 0) return false;

	// Caso base: 1 es potencia de 2
	if(n == 1){
		return true;
	}
	
	if(n%2 != 0) return false;
	
	return esPotenciaDeDos(n/2);
}