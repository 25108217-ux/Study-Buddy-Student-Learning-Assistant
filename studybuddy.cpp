#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <queue>
#include <stack>
#include <unordered_map>
#include <functional>
#include <limits>
#include <cctype>
using namespace std;

string esc(const string& s){ string o; for(char c:s){ if(c=='\\'||c=='"') o+='\\',o+=c; else if(c=='\n') o+="\\n"; else if(c=='\r'){} else if(c=='\t') o+="\\t"; else o+=c;} return o; }
string lower(string s){ for(char &c:s)c=(char)tolower((unsigned char)c); return s; }
void output(const string& s){ cout << "{\"result\":\"" << esc(s) << "\"}"; }
void bubble(vector<int>& a){ for(size_t i=0;i<a.size();i++) for(size_t j=0;j+1<a.size()-i;j++) if(a[j]>a[j+1]) swap(a[j],a[j+1]); }
void selection(vector<int>& a){ for(size_t i=0;i<a.size();i++){size_t m=i;for(size_t j=i+1;j<a.size();j++)if(a[j]<a[m])m=j;swap(a[i],a[m]);}}
void insertion(vector<int>& a){for(size_t i=1;i<a.size();i++){int x=a[i];int j=(int)i-1;while(j>=0&&a[j]>x){a[j+1]=a[j];--j;}a[j+1]=x;}}
void mergeSort(vector<int>&a,int l,int r){if(l>=r)return;int m=(l+r)/2;mergeSort(a,l,m);mergeSort(a,m+1,r);vector<int> t;int i=l,j=m+1;while(i<=m&&j<=r)t.push_back(a[i]<=a[j]?a[i++]:a[j++]);while(i<=m)t.push_back(a[i++]);while(j<=r)t.push_back(a[j++]);for(int k=0;k<(int)t.size();k++)a[l+k]=t[k];}
int partitionQ(vector<int>&a,int l,int r){int p=a[r],i=l-1;for(int j=l;j<r;j++)if(a[j]<=p)swap(a[++i],a[j]);swap(a[i+1],a[r]);return i+1;}
void quickSort(vector<int>&a,int l,int r){if(l<r){int p=partitionQ(a,l,r);quickSort(a,l,p-1);quickSort(a,p+1,r);}}
int factorial(int n){return n<=1?1:n*factorial(n-1);} // non-tail recursion
struct Node{int value;Node*next;Node(int v):value(v),next(nullptr){}};
string listDemo(){Node*head=new Node(10);head->next=new Node(20);head->next->next=new Node(30);Node*n=new Node(15);n->next=head->next;head->next=n;ostringstream s;s<<"Singly linked list after insertAfterValue(10, 15): ";for(Node*p=head;p;p=p->next)s<<p->value<<(p->next?" -> ":"");while(head){Node*t=head;head=head->next;delete t;}return s.str();}
string treeTraversal(){struct T{int v;T*l,*r;T(int x):v(x),l(nullptr),r(nullptr){}};T*a=new T(8);a->l=new T(4);a->r=new T(12);a->l->l=new T(2);a->l->r=new T(6);a->r->l=new T(10);a->r->r=new T(14);ostringstream s;s<<"Binary tree traversals (sample tree):\nInorder: ";function<void(T*)>in=[&](T*x){if(x){in(x->l);s<<x->v<<" ";in(x->r);}};in(a);s<<"\nPreorder: ";function<void(T*)>pre=[&](T*x){if(x){s<<x->v<<" ";pre(x->l);pre(x->r);}};pre(a);s<<"\nPostorder: ";function<void(T*)>post=[&](T*x){if(x){post(x->l);post(x->r);s<<x->v<<" ";}};post(a);s<<"\nLevel order: ";queue<T*>q;q.push(a);while(!q.empty()){T*x=q.front();q.pop();s<<x->v<<" ";if(x->l)q.push(x->l);if(x->r)q.push(x->r);}return s.str();}
string graphDemo(){vector<vector<int>>g={{1,2},{0,3},{0,3},{1,2,4},{3}};ostringstream s;s<<"Graph adjacency list: 0:{1,2}, 1:{0,3}, 2:{0,3}, 3:{1,2,4}, 4:{3}\nBFS from 0: ";vector<bool>v(5);queue<int>q;q.push(0);v[0]=1;while(!q.empty()){int x=q.front();q.pop();s<<x<<" ";for(int y:g[x])if(!v[y])v[y]=1,q.push(y);}fill(v.begin(),v.end(),false);s<<"\nDFS from 0: ";function<void(int)>dfs=[&](int x){v[x]=1;s<<x<<" ";for(int y:g[x])if(!v[y])dfs(y);};dfs(0);s<<"\nShortest path example (weighted): Dijkstra distances from A: A=0, B=4, C=2, D=5";return s.str();}
string demo(string c){c=lower(c);if(c.find("array")!=string::npos)return "Array example: int values[5] = {12, 7, 19, 3, 10};\nIndex access values[2] = 19. A 2D array stores rows and columns, e.g. int grid[2][3].";
if(c.find("bubble")!=string::npos)return "Bubble Sort repeatedly compares adjacent values and swaps them when out of order. After each pass, the largest remaining value moves to the end. Time: O(n^2), space: O(1).";
if(c.find("selection")!=string::npos)return "Selection Sort repeatedly finds the minimum element in the unsorted part and places it at the front. Time: O(n^2), space: O(1).";
if(c.find("insertion")!=string::npos)return "Insertion Sort grows a sorted prefix by shifting larger values right and inserting the current value. Best: O(n), average/worst: O(n^2).";
if(c.find("merge")!=string::npos)return "Merge Sort divides the array into halves, recursively sorts them, then merges sorted halves. Time: O(n log n), extra space: O(n).";
if(c.find("quick")!=string::npos)return "Quick Sort selects a pivot, partitions values around it, then recursively sorts both partitions. Average: O(n log n); worst: O(n^2).";
if(c.find("linked")!=string::npos)return listDemo()+"\nDoubly linked nodes also keep a previous pointer. Traversal follows next/previous links.";
if(c.find("stack")!=string::npos)return "Stack follows LIFO (Last In, First Out). Push adds at the top; pop removes the top. Array and linked-list implementations are possible. Example: push(10), push(20), pop() removes 20.";
if(c.find("recursion")!=string::npos)return "Recursion: a function calls itself and must have a base case. factorial(5) = 5×4×3×2×1 = 120. This is non-tail recursion because multiplication remains after the recursive call. Tail recursion performs the recursive call as its final operation.";
if(c.find("queue")!=string::npos)return "Queue follows FIFO (First In, First Out). enqueue inserts at rear; dequeue removes from front. Circular queues reuse free array positions; deque supports both ends; priority queues remove by priority.";
if(c.find("tree")!=string::npos)return treeTraversal();
if(c.find("avl")!=string::npos)return "AVL tree is a self-balancing BST. Balance factor = height(left) − height(right), allowed values −1, 0, +1. LL uses right rotation; RR uses left rotation; LR uses left then right; RL uses right then left.";
if(c.find("heap")!=string::npos)return "A max-heap keeps the largest key at the root; a min-heap keeps the smallest. Heap deletion replaces root with last item and heapifies. Heap Sort builds a max-heap then repeatedly extracts the maximum. Time: O(n log n).";
if(c.find("hash")!=string::npos)return "A hash function maps a key to a table index. Collisions can be handled by chaining (linked lists) or open addressing (linear/quadratic probing, double hashing). Good distribution reduces collisions.";
if(c.find("graph")!=string::npos||c.find("bfs")!=string::npos||c.find("dfs")!=string::npos||c.find("dijkstra")!=string::npos||c.find("bellman")!=string::npos)return graphDemo()+"\nBellman-Ford relaxes every edge V−1 times and can detect negative cycles.";
return "StudyBuddy DSA Lab: choose a listed topic to see its explanation and a C++ demonstration.";}
int main(int argc,char**argv){if(argc<2){output("StudyBuddy C++ engine ready.");return 0;}string op=argv[1];if(op=="demo"){string c;for(int i=2;i<argc;i++){if(i>2)c+=' ';c+=argv[i];}output(demo(c));}
else if(op=="sort"){if(argc<4){output("Usage: sort algorithm numbers...");return 0;}string alg=lower(argv[2]);vector<int>a;for(int i=3;i<argc;i++)try{a.push_back(stoi(argv[i]));}catch(...){}if(alg=="bubble")bubble(a);else if(alg=="selection")selection(a);else if(alg=="insertion")insertion(a);else if(alg=="merge"){if(!a.empty())mergeSort(a,0,(int)a.size()-1);}else if(alg=="quick"){if(!a.empty())quickSort(a,0,(int)a.size()-1);}else{output("Unknown sorting algorithm.");return 0;}ostringstream s;s<<"Sorted output: ";for(size_t i=0;i<a.size();i++)s<<a[i]<<(i+1<a.size()?", ":"");output(s.str());}
else if(op=="search"){string query;for(int i=2;i<argc;i++){if(i>2)query+=' ';query+=argv[i];}vector<string>topics={"C++ Programming Environment","Primitive Data Types","Bubble Sort","Selection Sort","Insertion Sort","Merge Sort","Quick Sort","Arrays","Singly Linked List","Doubly Linked List","Stack","Recursion","Queue","Binary Trees","Tree Traversal","Linear Search","AVL Trees","Heap Sort","Hash Tables","Graphs","Breadth First Search","Depth First Search","Dijkstra Algorithm","Bellman-Ford Algorithm"};string q=lower(query);ostringstream s;int count=0;for(auto&t:topics)if(lower(t).find(q)!=string::npos){s<<"• "<<t<<"\n";count++;}if(!count)s<<"No matching topic found. Try a broader keyword.";output(s.str());}
else output("Unknown operation.");}
