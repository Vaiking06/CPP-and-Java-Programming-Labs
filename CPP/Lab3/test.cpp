#include<bits/stdc++.h>
using namespace std;

struct Node{
	int val;
	Node* next;
	
	Node(int v){
		val = v;
		next = NULL;
	}
	
	Node(int v, Node* x){
		val = v;
		next = x;
	}
};

int main(){
	vector<Node*> V(2);
	Node* N1 = new Node(2);
	Node* N0 = new Node(1, N1);
	V[1] = N1;
	V[0] = N0;
	while (N0){
		Node* temp = N0;
		N0=N0->next;
		free(temp);
	}
	cout << V[0]->val << " " << V[1]->val << endl;
}
