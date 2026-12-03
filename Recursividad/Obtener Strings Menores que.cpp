/*
Implemente el método estático y recursivo getStringsShorterThan que recibe como parámetros una lista de strings 
y un número k. El método retorna una nueva lista con las palabras de la lista original cuya longitud es menor a k.
La complejidad de su implementación debe ser O(n).
*/

#include<iostream>
#include<vector>  //Equivalente a ArrayList en Java
#include<string>

using namespace std;

// Prototipos
vector<string> getStringsShorterThan(const vector<string>&, int);
void auxiliar(const vector<string>&, int, size_t, vector<string>& resultado);

int main(){
	vector<string> palabras = {"sol", "computadora", "c++", "hola", "estructuras"};
	vector<string> cortas = getStringsShorterThan(palabras, 5);
	
	for(const string& p: cortas){
		cout<<p<< " ";
	}
	
	cout<<endl;
	
	return 0;
}

// Definiciones
vector<string> getStringsShorterThan(const vector<string>& original, int k){
	vector<string> resultado;
	if(k <= 0) return resultado;
	auxiliar(original, k, 0, resultado);
	return resultado;
}

void auxiliar(const vector<string>& original, int k, size_t i, vector<string>& resultado){
	if(i >= original.size()) return;
	
	// La función .size() me devuelve el tipo de dato size_t, por ello necesito hacer un cast a int
	// El cast no es obligatorio, pero puede mostrar warnings, es una buena práctica
	if(static_cast<int>(original[i].size()) < k){
		resultado.push_back(original[i]);
	}
	
	auxiliar(original, k, i+1, resultado);
}






