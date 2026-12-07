/*
public String longestCommonPrefix(ArrayList<String> strs): Este método recibe un ArrayList de cadenas de texto 
strs y devuelve el prefijo común más largo entre todas las cadenas del arreglo. Si no existe un prefijo común 
entre las cadenas, el método debe retornar una cadena vacía "". Por ejemplo, si el ArrayList 
["flower", "flow", "flight"] se recibe como parámetro, el resultado sería "fl", ya que todas las cadenas 
comienzan con ese prefijo.
*/

#include <iostream>
#include <string>
#include "../TDAs/ArrayList.h"

using namespace std;

string longestCommonPrefix(ArrayList<string>&);

int main(){
	
	
	return 0;
}

string longestCommonPrefix(ArrayList<string>& strs){
	string resultado = "";
	
	// Debe tener mínimo 2 elementos para comparar
	if(strs.isEmpty()) return resultado;
	if(strs.size() == 1) return strs.get(0);

	bool bandera = true;
	int i = 0;
	
	while(bandera && i < strs.get(0).size()){
		
		char letra = strs.get(0)[i];
		int contador = 1;
		for(int j = 1; j < strs.size() && bandera; j++){
			string palabra = strs.get(j);
			if(palabra.size() > i && palabra[i] == letra){
				contador++;
			} else{
				bandera = false;
			}
		}
		
		if(contador == strs.size() && bandera){
			resultado += letra;
			i++;
		}
	}
	
	return resultado;
}