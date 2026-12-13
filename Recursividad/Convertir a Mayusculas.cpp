/*String aMayusculas(String s).Debe retornar una nueva cadena donde todos los caracteres
alfabéticos se encuentren en mayúscula. Implementar este método usando substring*/

#include<iostream>
#include<string>

using namespace std;

string aMayusculas(string);

int main(){
	
	string s;
	
	cout<<"Ingrese palabras: "; getline(cin, s);
	cout<<"Se convirtio a mayusculas: "<<aMayusculas(s)<<endl;
	
	return 0;
}

string aMayusculas(string s){
	
	// Caso base: La lista está vacía o llegamos al último caracter
	if(s.length() == 0) return "";
	
	// Obtenemos la primera letra y la convertimos a mayuscula
	char c = toupper(s[0]);
	
	// Concatenamos la letra actual con las que siguen
	// En cada llamada recursiva pasamos la misma cadena, pero desde la posición 1.
	return c + aMayusculas(s.substr(1));
}