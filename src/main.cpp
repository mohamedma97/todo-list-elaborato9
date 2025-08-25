
#include "TodoList.hpp"
#include "FileStorage.hpp"
#include <iostream>
#include <limits>

static void printItem(const TodoItem& t){
    std::cout<<"["<<t.id<<"] "<<(t.done?"(x) ":"( ) ")<<t.title;
    if(!t.category.empty()) std::cout<<"  #"<<t.category;
    if(t.dueDate) std::cout<<"  (due: "<<*t.dueDate<<")";
    std::cout<<"\n";
}
static int askInt(const std::string& p){
    std::cout<<p; int x;
    while(!(std::cin>>x)){ std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); std::cout<<"Valore non valido. Riprovare: "; }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); return x;
}
static std::string askLine(const std::string& p){ std::cout<<p; std::string s; std::getline(std::cin,s); return s; }

int main(){
    TodoList list;
    const std::string path = "data/todos.txt";
    int nextId = 1; auto loaded = FileStorage::load(path, nextId);
    list.raw() = loaded; list.nextIdRef() = nextId;

    std::cout<<"==== To-Do List ====\n";
    bool running=true;
    while(running){
        std::cout<<"\nMenu:\n1) add\n2) list\n3) done\n4) remove\n5) find text\n6) find by category\n7) save\n0) exit\nScelta: ";
        int ch; if(!(std::cin>>ch)){ std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); continue; }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        switch(ch){
            case 1: {
                std::string title = askLine("Titolo: ");
                if(title.empty()){ std::cout<<"Titolo vuoto non consentito.\n"; break; }
                std::string cat = askLine("Categoria (facoltativa): ");
                std::string due = askLine("Scadenza (YYYY-MM-DD, vuoto se nessuna): ");
                if(due.empty()) list.add(title, cat);
                else list.add(title, cat, due);
                std::cout<<"Aggiunto.\n"; break;
            }
            case 2: { for(const auto& t: list.listAll()) printItem(t); break; }
            case 3: { int id=askInt("ID da segnare completato: "); std::cout<<(list.markDone(id,true)?"Ok.\n":"ID non trovato.\n"); break; }
            case 4: { int id=askInt("ID da rimuovere: "); std::cout<<(list.removeById(id)?"Rimosso.\n":"ID non trovato.\n"); break; }
            case 5: { auto q=askLine("Testo: "); auto v=list.findByText(q); for(const auto& t:v) printItem(t); std::cout<<v.size()<<" risultato/i.\n"; break; }
            case 6: { auto c=askLine("Categoria: "); auto v=list.findByCategory(c); for(const auto& t:v) printItem(t); std::cout<<v.size()<<" risultato/i.\n"; break; }
            case 7: { FileStorage::save(path, list.raw()); std::cout<<"Salvato su '"<<path<<"'.\n"; break; }
            case 0: running=false; break;
            default: break;
        }
    }
    return 0;
}
