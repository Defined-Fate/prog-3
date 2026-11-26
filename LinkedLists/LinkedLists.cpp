#include <climits>
#include <iostream>

//za doma napravigo da raboti za pocetokot da go menuva elementot
//dodaj stop na removeNode ako index e nadvor od listata;
//napavija removeValue func


//CLL

struct CLLNode {
  int data;
  CLLNode* next = nullptr;

  CLLNode(int d, CLLNode* n = nullptr):data(d),next(n){}
};

struct CLL{
  CLLNode *start;
  int size;

  CLL():start(nullptr), size(0) {}

  ~CLL(){
    CLLNode *p = start;
    for(int i = 0; i < size; i++){
      CLLNode *next = p->next;
      delete p;
      p = next;
    }
  }

  CLLNode *moving(int n){
    CLLNode *p = start;
    for(int i = 0 ; i < n; i++) p = p->next;
    return p;
  }

  bool addNode(int data, int index = INT_MAX){
    CLLNode *n = new CLLNode(data);
    if(!start){
      n->next = n;
      start = n;
      size = 1;
      return true;
    }

    if(index == 0){
      start = n;
      size++;
      return true;
    }
    if(index > size) index = size;

    CLLNode *end = moving(index == 0 ? size - 1 : index - 1);

    n->next = end->next;
    end->next = n;
    size++;
    return true;
  }

  bool removeNode(int index){
    if(index < size) return false;

    if(size == 1){
      delete start;
      start = nullptr;
      size = 0;
      return true;
    }

    CLLNode *end = moving(index == 0 ? size - 1 : index - 1);

    CLLNode *Deletion = end->next;
    end->next = Deletion->next;
    if(Deletion == start) start = Deletion->next;
    delete Deletion;
    size--;
    return true;
  }

  bool removeValue(int n, bool removeAll = false){
    int count = size;

    CLLNode *end = moving(size-1);

    for(int i = 0; i < count; i++){
      CLLNode *p = end->next;
      if(p->data == n){
        if(size == 1){
          delete p;
          start = nullptr;
          size = 0;
          return true;
        }
        end->next = p->next;
        if(p == start) start = p->next;
        delete p;
        size--;
        if(!removeAll) return true;
      }

      else end = p;
    }

    return true;
  }

  void ElShifto(int n){
    if(size < 2|| n <= 0) return;
    n %= size;
    start = moving(size - n);
  }
};

//DoublyLinkList

struct DLLNode {
  int data;
  DLLNode *next = nullptr;
  DLLNode *prev = nullptr;

  DLLNode (int d, DLLNode* n = nullptr, DLLNode* p = nullptr): data(d), next(n), prev(p) {}
};

struct DLL {
  DLLNode *start;
  DLLNode *end;
  DLL():start(nullptr), end(nullptr){}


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
  
  void unLinkNode(DLLNode *d){
    if(d->prev) d->prev->next = d->next; 
    if(d->next) d->next->prev = d->prev;
  }

  bool addNode(int data, int index = INT_MAX){
    DLLNode *n = new DLLNode(data);
    if(!start){
      start = end = n;
      return true;
    }

    if(index == 0){
      n->next = start;
      start->prev = n;
      start = n;
      return true;
    }

    DLLNode*p = start;
    int counter = 0;
    while(p->next && counter < index) {
      p = p->next;
      counter++;
    }

    n->next = p->next;
    n->prev = p;
    if(p->next) p->next->prev = n;
    else end = n;
    p->next = n;
    return true;
  }

  bool removeNode(int n){
    DLLNode* p = start;
    int counter = 0;
    while (p && counter < n) {
      p = p->next;
      counter++;
    }

    if(!p) return false;

    unLinkNode(p);
    delete p;
    return true;
  }

  bool removeValue(int n, bool removeAll = false){
    DLLNode* p = start;
    while (p) {
      if(p->data == n){
        unLinkNode(p);
        delete p;
        if(!removeAll) return true;
      }

      p = p->next;
    }
    
    return true;
  }

  void ElShifto(int n){
    if(!start || !start->next || n <= 0) return;

    int len = 0;
    for(DLLNode *p = start; p; p = p->next) len++;

    n %= len;
    if(n == 0) return;

    DLLNode *end1 = start;
    for(int i = 0; i < len - n - 1; i++){
      end1 = end1->next;
    }

    DLLNode *start1 = end1->next;

    end->next = start;
    start->prev = end;

    start = start1;
    end = end1;
    end->next = nullptr;
    start->prev = nullptr;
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
    if(index == 0){
      n->next = start;
      return true;
    }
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

    auto x = p->next;
    p->next = p->next->next;
    delete x;
    return true;
  }

  bool removeValue(int n, bool removeAll=false){
    SLLNode *p = start;
    if(removeAll){

      while (p->next) {
        if(p->next->data == n){
          auto x = p->next;
          p->next = p->next->next;
          delete x;
        }
        p = p->next;
      }

      return true;
    }
    else{
        while (p->next) {
          if(p->next->data == n){
            auto x = p->next;
            p->next = p->next->next;
            delete x;
            return true;
          }
          p = p->next;
        }
        return true;
    }
    return false;
  }

  void ElShifto(int n){
    if (!start || !start->next || n <= 0) return;

    int len = 1;
    SLLNode *end = start;
    while(end->next){
      end = end->next;
      len++;
    }

    n %= len;
    if(n == 0) return;

    SLLNode *end1 = start;
    for(int i = 0; i < len - n - 1; i++){
      end1 = end1->next;
    }

    end->next = start;
    start = end1->next;
    end1->next = nullptr;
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
