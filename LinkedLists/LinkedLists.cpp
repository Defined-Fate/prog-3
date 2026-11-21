#include <climits>
#include <iostream>

//za doma napravigo da raboti za pocetokot da go menuva elementot
//dodaj stop na removeNode ako index e nadvor od listata;
//napavija removeValue func

struct DLLNode {
  int data;
  DLLNode *next = nullptr;
  DLLNode *prev = nullptr;
};

struct DLL {
  DLLNode *start;
  
  DLL():start(nullptr){}


  ~DLL(){
    DLLNode *p = start;
    if(p){
      while (p) {
        DLLNode *next;
        DLLNode *prev;
        next = p->next;
        delete p;
        p = next;
      }
    }
  }
};

// Single LinkedList
struct SLLNode {
  int data;
  SLLNode* next = nullptr;

  SLLNode(int d, SLLNode* n = nullptr):data(d),next(n){}
};

struct SLL {
  SLLNode *start;

  SLL():start(nullptr){}

  ~SLL(){
    SLLNode *p = start;
    if(p){
      while (p) {
        SLLNode *next;
        next = p->next;
        delete p;
        p = next;
      }
    }
  }

  void print(){
    SLLNode *p = start;
    while (p) {
      std::cout << p->data << "->";
      p = p->next;
    }
    std::cout << "Null";
  }

  bool addNode(int data, int index = INT_MAX){
    SLLNode *n = new SLLNode(data);
    if(!start) {start = n; return true;}

    SLLNode *p = start;
    int counter = 0;
    while (p->next && counter<index) {
      p = p->next;
      counter++;
    }

    n->next = p->next;
    p->next = n;
    return true;
  }

  bool removeNode(int index){
    SLLNode *p = start;
    int counter = 0;
    while (p->next && counter<index) {
      p = p->next;
      counter++;
    }

    p->next = p->next->next;
    delete p->next;
    return true;
  }

  bool removeValue(int n, bool removeAll=false){
    SLLNode *p = start;
    if(removeAll){

      while (p->next) {
        if(p->next->data == n){
          p->next = p->next->next;
          delete p->next;
        }
        p = p->next;
      }

      return true;
    }
    else{
        while (p->next) {
          if(p->next->data == n){
            p->next = p->next->next;
            delete p->next;
            return true;
          }
          p = p->next;
        }
    }
    return false;
  }
};

int main (int argc, char *argv[]) {
  SLL l;
  l.addNode(1);
  l.addNode(2);
  l.addNode(3);
  l.addNode(4);
  l.addNode(5);

  l.addNode(6);
  l.print();
}
