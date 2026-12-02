/*
Recibe un objeto de tipo String y retorna true si la palabra está ordenada alfabéticamente (es decir, 
cada carácter es menor o igual que el siguiente), o false en caso contrario. Por ejemplo, para
"abdfg" debe retornar true, y para "abca" debe retornar false.
*/

#include<iostream>
#include<string>

using namespace std;

// &: le digo al programa que voy a tocar la variable orignal
// const: le prometo al programa que solo voy a leerla, no modificarla
// size_t: Tipo de dato que solo guarda enteros positivos
bool estaOrdenadaAlfabeticamente(const string&, size_t i = 0);

int main(){
	
	string prueba1 = "abdfg";
	string prueba2 = "abca";
	
	// Le decimos al programa que imprima booleanos como 'true' y 'false'
	cout<<boolalpha;
	cout<<prueba1<<" -> "<<estaOrdenadaAlfabeticamente(prueba1)<<endl;
	cout<<prueba2<<" -> "<<estaOrdenadaAlfabeticamente(prueba2)<<endl;
	
	return 0;
}

bool estaOrdenadaAlfabeticamente(const string& palabra, size_t i){
	
	// Case base: Llegamos al último caracter
	if(i+1 >= palabra.length()){
		return true;
	}	
	
	// Si la letra actual es mayor que la anterior no esta ordenado
	if(palabra[i] > palabra[i+1]){
		return false;
	}
	
	return estaOrdenadaAlfabeticamente(palabra, i+1);
}