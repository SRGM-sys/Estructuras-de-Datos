// TDA LinkedList (Circular Simplemente Enlazada)

// Guardas de inclusión de cabecera
#ifndef CSLINKEDLIST_H
#define CSLINKEDLIST_H

#include <iostream>
#include <string>
#include <sstream>  
#include <stdexcept>

// Definimos clase genérica
template <typename E>
class CSLinkedList{
	
private:
	
	struct Node{
		E data;
		Node* next;
		
		Node(const E& element){
			data = element;
			next = nullptr;
		}
	};
	
	Node* head;
	Node* tail;
	int count;  //Tamaño
	
	// Esto va con el constructor de copia
	void copiarDesde(const CSLinkedList<E>& other){
		head = nullptr;
		tail = nullptr;
		count = 0;
		
		Node* current = other.head;
		
		for(int i = 0; i < other.count; i++){
			addLast(current->data);
			current = current->next;
		}
	}
	
	// Devuelve el Nodo de ese índice exacto
	Node* getNode(int index) const{
		Node* current = head;
		for(int i=0; i < index; i++){
			current = current->next;
		}
		
		return current;
	}
	
	void checkIndex(int i) const{
		if(i < 0 || i >= count){
			throw std::out_of_range("Indice fuera de rango");
		}
	}
	
	// Esto si añadimos elementos a una lista vacía
	void configurarVacio(Node* newNode){
		head = newNode;
		tail = newNode;
		
		// Al ser circular, básicamente se apunta a sí mismo al inicio
		tail->next = head;
	}
	
	void anularExtremos(){
		head = nullptr;
		tail = nullptr;
	}
	
	// Con esto obtenemos el elemento del nodo y eliminamos el nodo
	E removerElemento(Node* removedNode){
		E removedElement = removedNode->data;
		delete removedNode;
		count--;
		return removedElement;
	}
	
	
public:
	
	// Constructor por defecto
	CSLinkedList(){
		head = nullptr;
		tail = nullptr;
		count = 0;
	}
	
	// Constructor de copia
	CSLinkedList(const CSLinkedList<E>& other){
		copiarDesde(other);
	}
	
	// Operador de asignación (=)
	CSLinkedList<E>& operator=(const CSLinkedList<E>& other){
		// Si ambas listas son diferentes
		if(this != &other){
			clear();
			copiarDesde(other);
		}
		
		return *this;
	}
	
	// Destructor
	~CSLinkedList(){
		clear();
	}
	
	// ========================== IMPLEMENTACIÓN CSLINKEDLIST ===================
	
	void addFirst(const E& e){
		Node* newNode = new Node(e);
		
		if(isEmpty()) configurarVacio(newNode);
		
		else{
			newNode->next = head;
			head = newNode;
			tail->next = head;
		}
		
		count++;
	}
	
	void addLast(const E& e){
		Node* newNode = new Node(e);
		
		if(isEmpty()) configurarVacio(newNode);
		
		else{
			tail->next = newNode;
			tail = newNode;
			tail->next = head;
		}
		
		count++;
	}
	
	E removeFirst(){
		if(isEmpty()) throw std::out_of_range("La lista esta vacia");
		
		Node* removedNode = head;
		
		if(count == 1) anularExtremos();
		else{
			head = head->next;
			tail->next = head;
		}
		
		return removerElemento(removedNode);
	}
	
	E removeLast(){
		if(isEmpty()) throw std::out_of_range("La lista esta vacia");
		
		Node* removedNode = tail;
		
		if(count == 1) anularExtremos();
		else{
			Node* previoTail = getNode(count-2);
			tail = previoTail;
			tail->next = head;
		}
		
		return removerElemento(removedNode);
	}
	
	int size() const{
		return count;
	}
	
	bool isEmpty() const{
		return count == 0;
	}
	
	void clear(){
		for(int i = 0; i < count; i++){
			Node* temp = head;
			head = head->next;
			delete temp;
		}
		head = nullptr;
		tail = nullptr;
		count = 0;
	}
	
	bool add(int i, const E& element){
		if(i > count || i < 0) return false;
		
		if(i == 0) addFirst(element);
		else if(i == count) addLast(element);
		else{
			// 1) Creamos un nodo
			// 2) Obtenemos un previo
			// 3) Actualizamos conexiones
			Node* newNode = new Node(element);
			Node* previousNode = getNode(i-1);
			newNode->next = previousNode->next;
			previousNode->next = newNode;
			
			count ++;
		}
		
		return true;
	}
	
	E remove(int i){
		checkIndex(i);
		
		if(i == 0) return removeFirst();
		if(i == count-1) return removeLast();
		
		// Obtenemos el nodo a remover y sus adyacientes
		Node* previousNode = getNode(i-1);
		Node* removedNode = previousNode->next;
		Node* nextNode = removedNode->next;
		
		// Actualizamos conexiones
		previousNode->next = nextNode;
		
		// Eliminamos el nodo
		return removerElemento(removedNode);
	}
	
	E get(int i) const{
		checkIndex(i);
		return getNode(i)->data;
	}
	
	E set(int i, const E& element){
		checkIndex(i);
		Node* node = getNode(i);
		E oldElement = node->data;
		node->data = element;
		return oldElement;
	}
	
	std::string toString() const{
		std::ostringstream oss;
		oss << "[";
		Node* current = head;
		for(int i = 0; i < count; i++){
			oss << current->data;
			// Si no es el último elemento
			if(i < count-1){
				oss << ", ";
			}
			current = current->next;
		}
		oss << "]";
		return oss.str();
	}
	
	// Función amiga para presentar lista de listas
	friend std::ostream& operator<<(std::ostream& os, const CSLinkedList<E>& list){
		os << list.toString();
		return os;
	}
	
};

#endif

