/*
public int contarVocales: Recibe un objeto de tipo String y retorna la cantidad de vocales (a, e, i, o, u, 
sin distinguir mayúsculas de minúsculas) que contiene. Por ejemplo, para "Hola Mundo" debe retornar 4.
*/

#include<iostream>
#include<string>
#include<cctype> //Para usar tolower

using namespace std;

int contarVocales(const string&);
int contarVocalesAux(const string&, size_t i = 0);

int main(){
	
	string frase;
	// Con getline puedo guardar frases completas
	cout<<"Ingrese una frase: "; getline(cin, frase);
	cout<<"Cantidad de vocales: "<<contarVocales(frase)<<endl;
	
	return 0;
}

int contarVocales(const string& frase){
	return contarVocalesAux(frase, 0);
}

int contarVocalesAux(const string& frase, size_t i){
	if(i >= frase.length()){
		return 0;
	}
	
	char c = tolower(frase[i]);
	switch(c){
		case 'a':
		case 'e':
		case 'i':
		case 'o':
		case 'u':
			return 1 + contarVocalesAux(frase, i+1);
		default:
			return contarVocalesAux(frase, i+1);
	}
}