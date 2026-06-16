#include <bits/stdc++.h>
using namespace std;


void clearCin() 
{
    if (cin.fail()) 
    {
        cin.clear();
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string readLinePrompt(const string &prompt)
{
    cout << prompt;
    string s;
    getline(cin, s);
    if (s.size() == 0) 
    {
        getline(cin, s);
    }
    return s;
}

void printComplexity(const string &name, const string &time, const string &space) 
{
    cout << "[" << name << "] Time Complexity: " << time << ", Space Complexity: " << space << '\n';
}

/* -------------------- DOCTORS (ARRAY of structs) -------------------- */
const int MAX_DOC = 200;
struct Doctor 
{
    string name;
    string specialization;
};
vector<Doctor> doctors;

void loadDoctorsFromFile(const string &fn="doctors.txt") 
{
    doctors.clear();
    ifstream in(fn);
    if (!in) 
        return;
    string line;
    while (getline(in, line)) 
    {
        if (line.empty()) 
            continue;
        stringstream ss(line);
        string name, spec;
        getline(ss, name, '|');
        getline(ss, spec, '|');
        doctors.push_back({name, spec});
    }
    in.close();
}

void saveDoctorsToFile(const string &fn="doctors.txt") 
{
    ofstream out(fn);
    for (auto &d : doctors) 
        out << d.name << '|' << d.specialization << "|\n";
    out.close();
}

void addDoctor() 
{
    if ((int)doctors.size() >= MAX_DOC) 
    { 
        cout << "Doctor list full.\n"; 
        return; 
    }
    string name = readLinePrompt("Enter doctor name: ");
    string spec = readLinePrompt("Enter specialization: ");
    doctors.push_back({name, spec});
    cout << "Doctor added.\n";
}

void showDoctors() 
{
    if (doctors.empty()) 
    { 
        cout << "No doctors.\n"; 
        return; 
    }
    cout << "Doctors:\n";
    for (size_t i=0; i<doctors.size(); ++i) 
    {
        cout << i+1 << ". " << doctors[i].name << " (" << doctors[i].specialization << ")\n";
    }
}

int linearSearchDoctor(const string &name) 
{
    for (size_t i=0; i<doctors.size(); ++i)
        if (doctors[i].name == name) 
            return (int)i;
    return -1;
}

void deleteDoctor() 
{
    showDoctors();
    if (doctors.empty()) 
        return;
    int idx; 
    cout << "Enter index to delete: "; 
    cin >> idx; 
    clearCin();
    if (idx <= 0 || idx > (int)doctors.size()) 
    { 
        cout << "Invalid.\n"; 
        return; 
    }
    doctors.erase(doctors.begin()+idx-1);
    cout << "Deleted.\n";
}

void updateDoctor() 
{
    showDoctors();
    if (doctors.empty()) 
        return;
    int idx; 
    cout << "Enter index to update: "; 
    cin >> idx; 
    clearCin();
    if (idx <= 0 || idx > (int)doctors.size()) 
    { 
        cout << "Invalid.\n"; 
        return; 
    }
    string name = readLinePrompt("New name (leave empty to keep): ");
    string spec = readLinePrompt("New specialization (leave empty to keep): ");
    if (!name.empty()) 
        doctors[idx-1].name = name;
    if (!spec.empty()) 
        doctors[idx-1].specialization = spec;
    cout << "Updated.\n";
}

/* -------------------- PATIENTS (Singly Linked List) -------------------- */
struct PNode 
{
    int id;
    string name;
    int age;
    string prob;
    PNode *next;
    PNode(int _id=0, string _name="", int _age=0, string _prob="") : id(_id), name(_name), age(_age), prob(_prob), next(nullptr) {}
};
PNode *pHead = nullptr;

void loadPatientsFromFile(const string &fn="patients.txt") 
{
    
    while (pHead) 
    { 
        PNode *t = pHead; 
        pHead = pHead->next; 
        delete t; 
    }
    ifstream in(fn);
    if (!in) 
        return;
    string line;
    while (getline(in,line)) 
    {
        if(line.empty()) 
            continue;
        stringstream ss(line);
        string id_s, name, age_s, prob;
        getline(ss, id_s, '|'); 
        getline(ss, name, '|'); 
        getline(ss, age_s, '|'); 
        getline(ss, prob, '|');
        PNode *n = new PNode(stoi(id_s), name, stoi(age_s), prob);
        if (!pHead) 
            pHead = n;
        else 
        {
            PNode *t = pHead; 
            while (t->next) 
                t = t->next; 
            t->next = n;
        }
    }
    in.close();
}

void savePatientsToFile(const string &fn="patients.txt") 
{
    ofstream out(fn);
    PNode *t = pHead;
    while (t) 
    {
        out << t->id << '|' << t->name << '|' << t->age << '|' << t->prob << "|\n";
        t = t->next;
    }
    out.close();
}

void addPatient() 
{
    int id, age;
    cout << "Enter patient id: "; 
    cin >> id; 
    clearCin();
    string name = readLinePrompt("Enter name: ");
    cout << "Enter age: "; 
    cin >> age; 
    clearCin();
    string prob = readLinePrompt("Enter problem: ");
    PNode *n = new PNode(id, name, age, prob);
    if (!pHead) 
        pHead = n;
    else 
    { 
        PNode *t = pHead; 
        while (t->next) 
            t = t->next; 
        t->next = n; 
    }
    cout << "Patient added.\n";
}

void showPatients() 
{
    if (!pHead) 
    { 
        cout << "No patients.\n"; 
        return; 
    }
    cout << "Patients:\n";
    PNode *t = pHead;
    while (t) 
    {
        cout << "ID:" << t->id << " Name:" << t->name << " Age:" << t->age << " Prob:" << t->prob << '\n';
        t = t->next;
    }
}

PNode* findPatientById(int id) 
{
    PNode *t = pHead;
    while (t) 
    { 
        if (t->id == id) 
            return t; 
        t = t->next; 
    }
    return nullptr;
}

void updatePatient() 
{
    cout << "Enter patient id to update: "; 
    int id; 
    cin >> id; 
    clearCin();
    PNode *p = findPatientById(id);
    if (!p) 
    { 
        cout << "Not found.\n"; 
        return; 
    }
    string name = readLinePrompt("New name (leave empty to keep): ");
    string prob = readLinePrompt("New problem (leave empty to keep): ");
    cout << "New age (0 to keep): "; 
    int age; 
    cin >> age; 
    clearCin();
    if (!name.empty()) 
        p->name = name;
    if (!prob.empty()) 
        p->prob = prob;
    if (age > 0) 
        p->age = age;
    cout << "Patient updated.\n";
}

void deletePatientById() 
{
    if (!pHead) 
    { 
        cout << "No patients.\n"; 
        return; 
    }
    cout << "Enter patient id to delete: "; 
    int id;
    cin >> id; 
    clearCin();
    PNode *temp = pHead, *prev = nullptr;
    while (temp && temp->id != id) 
    { 
        prev = temp; 
        temp = temp->next; 
    }
    if (!temp) 
    { 
        cout << "Not found.\n"; 
        return; 
    }
    if (!prev) 
        pHead = temp->next; 
    else 
        prev->next = temp->next;
    delete temp; 
    cout << "Deleted.\n";
}

int countPatients() {
    int c=0; 
    PNode *t = pHead; 
    while (t) 
    { 
        ++c;
        t = t->next; 
    } 
    return c;
}

void reversePatients() {
    PNode *prev=nullptr, *cur=pHead, *nxt=nullptr;
    while (cur) 
    { 
        nxt = cur->next; 
        cur->next = prev; 
        prev = cur; 
        cur = nxt; 
    }
    pHead = prev;
    cout << "List reversed.\n";
}

void sortPatientsByAge() {
    printComplexity("LinkedListBubbleSort(age)", "O(n^2)", "O(1)");
    if (!pHead || !pHead->next) 
        return;
    bool swapped;
    do {
        swapped = false;
        PNode *a = pHead, *b = pHead->next;
        while (b) {
            if (a->age > b->age) 
            {
                swap(a->id, b->id);
                swap(a->name, b->name);
                swap(a->age, b->age);
                swap(a->prob, b->prob);
                swapped = true;
            }
            a = b; 
            b = b->next;
        }
    } while (swapped);
    cout << "Patients sorted by age.\n";
}

/* -------------------- EMERGENCY STACK -------------------- */
vector<string> emergencyStack;
void loadEmergencies(const string &fn="emergencies.txt") {
    emergencyStack.clear();
    ifstream in(fn); 
    if(!in) 
        return;
    string line; 
    while (getline(in,line)) 
        if(!line.empty()) 
            emergencyStack.push_back(line);
    in.close();
}

void saveEmergencies(const string &fn="emergencies.txt") 
{
    ofstream out(fn); 
    for (auto &s:emergencyStack) 
        out << s << '\n'; 
    out.close();
}

void pushCase() {
    string s = readLinePrompt("Enter emergency case: ");
    emergencyStack.push_back(s);
    cout << "Pushed.\n";
}
void popCase() {
    if (emergencyStack.empty()) 
    { 
        cout << "No emergencies.\n"; 
        return; 
    }
    cout << "Treating: " << emergencyStack.back() << '\n';
    emergencyStack.pop_back();
}
void showStack() {
    if (emergencyStack.empty()) 
    { 
        cout << "No emergencies.\n"; 
        return; 
    }
    cout << "Emergency stack (top to bottom):\n";
    for (int i=(int)emergencyStack.size()-1;i>=0;--i) 
        cout << emergencyStack[i] << '\n';
}

/* -------------------- APPOINTMENT QUEUE -------------------- */
deque<string> appointments;
void loadAppointments(const string &fn="appointments.txt") 
{
    appointments.clear(); 
    ifstream in(fn); 
    if(!in) 
        return; 
    string line; 
    while (getline(in,line)) 
        if(!line.empty()) 
            appointments.push_back(line); 
    in.close();
}

void saveAppointments(const string &fn="appointments.txt") 
{ 
    ofstream out(fn); 
    for (auto &s:appointments) 
        out << s << '\n'; 
    out.close(); 
}

void enqueueAppointment() 
{
    string name = readLinePrompt("Enter patient name for appointment: ");
    appointments.push_back(name);
    cout << "Enqueued.\n";
}
void dequeueAppointment() {
    if (appointments.empty()) 
    { 
        cout << "No appointments.\n"; 
        return; 
    }
    cout << "Calling: " << appointments.front() << '\n';
    appointments.pop_front();
}
void showQueue() {
    if (appointments.empty()) 
    { 
        cout << "No appointments.\n"; 
        return; 
    }
    cout << "Appointments queue:\n";
    int i=1; 
    for (auto &s:appointments) 
    { 
        cout << i++ << ". " << s << '\n'; 
    }
}

/* -------------------- BST (Patient IDs) -------------------- */
struct BNode 
{
    int key; 
    BNode *l,*r;
    BNode(int k): key(k), l(nullptr), r(nullptr) {}
};
BNode *bRoot = nullptr;

void loadBST(const string &fn="bst_ids.txt") 
{
    bRoot = nullptr;
    ifstream in(fn); 
    if(!in) 
        return; 
    int x; 
    while (in >> x) 
    {
        function<BNode*(BNode*,int)> insert = [&](BNode* root, int k)->BNode* 
        {
            if (!root) 
                return new BNode(k);
            if (k < root->key) 
                root->l = insert(root->l, k);
            else if (k > root->key) 
                root->r = insert(root->r, k);
            return root;
        };
        bRoot = insert(bRoot, x);
    }
    in.close();
}
void saveBST(const string &fn="bst_ids.txt") 
{
    ofstream out(fn);
    function<void(BNode*)> inorder = [&](BNode* r)
    { 
        if(!r) 
            return; 
        inorder(r->l); 
        out << r->key << '\n'; 
        inorder(r->r); 
    };
    inorder(bRoot); 
    out.close();
}

BNode* bstInsert(BNode* root, int k) 
{
    if (!root) 
        return new BNode(k);
    if (k < root->key) 
        root->l = bstInsert(root->l, k);
    else if (k > root->key) 
        root->r = bstInsert(root->r, k);
    return root;
}

bool bstSearch(BNode* root, int k) 
{
    if (!root) 
        return false;
    if (root->key == k) 
        return true;
    if (k < root->key) 
        return bstSearch(root->l, k);
    return bstSearch(root->r, k);
}

void bstInorder(BNode* root) 
{
    if (!root) return;
    bstInorder(root->l); 
    cout << root->key << ' '; 
    bstInorder(root->r);
}

/* -------------------- AVL (Rooms) -------------------- */
struct ANode 
{
    int key, h; 
    ANode *l,*r;
    ANode(int k): key(k), h(1), l(nullptr), r(nullptr) {}
};
ANode *avlRoot = nullptr;

int heightA(ANode* n)
{ 
    return n? n->h:0; 
}
int bf(ANode* n)
{
    return n? heightA(n->l)-heightA(n->r):0;
 }
ANode* rRotate(ANode* y) 
{
    ANode* x = y->l; 
    ANode* T2 = x->r;
    x->r = y; 
    y->l = T2;
    y->h = max(heightA(y->l), heightA(y->r))+1;
    x->h = max(heightA(x->l), heightA(x->r))+1;
    return x;
}
ANode* lRotate(ANode* x) 
{
    ANode* y = x->r; 
    ANode* T2 = y->l;
    y->l = x; 
    x->r = T2;
    x->h = max(heightA(x->l), heightA(x->r))+1;
    y->h = max(heightA(y->l), heightA(y->r))+1;
    return y;
}
ANode* avlInsert(ANode* node, int key) 
{
    if (!node) 
        return new ANode(key);
    if (key < node->key) 
        node->l = avlInsert(node->l, key);
    else if (key > node->key) 
        node->r = avlInsert(node->r, key);
    else 
        return node;
    node->h = 1 + max(heightA(node->l), heightA(node->r));
    int balance = bf(node);
    if (balance > 1 && key < node->l->key) 
        return rRotate(node);
    if (balance < -1 && key > node->r->key) 
        return lRotate(node);
    if (balance > 1 && key > node->l->key) 
    { 
        node->l = lRotate(node->l); 
        return rRotate(node); 
    }
    if (balance < -1 && key < node->r->key) 
    { 
        node->r = rRotate(node->r); 
        return lRotate(node); 
    }
    return node;
}
void avlIn(ANode* root) 
{ 
    if(!root) 
        return; 
    avlIn(root->l); 
    cout << root->key << ' '; 
    avlIn(root->r); 
}

void loadRooms(const string &fn="rooms.txt") 
{
    avlRoot = nullptr; 
    ifstream in(fn); 
    if(!in) 
        return; 
    int x; 
    while(in>>x)
        avlRoot = avlInsert(avlRoot, x); 
    in.close();
}
void saveRooms(const string &fn="rooms.txt") 
{
    ofstream out(fn); 
    function<void(ANode*)> inorder=[&](ANode* r)
    { 
        if(!r) 
            return; 
        inorder(r->l); 
        out<<r->key<<'\n'; 
        inorder(r->r); 
    }; 
    inorder(avlRoot); 
    out.close();
}

/* -------------------- MEDICINE MIN-HEAP -------------------- */
struct Med 
{ 
    string name; 
    int qty; 
};
vector<Med> meds;
void heapUpMed(int i) 
{ 
    while (i>0) 
    { 
        int p=(i-1)/2; 
        if (meds[p].qty <= meds[i].qty) 
            break; 
        swap(meds[p], meds[i]); 
        i=p; 
    } 
}
void heapDownMed(int i) 
{
    int n = meds.size();
    while (true) 
    {
        int l = 2*i+1, r = 2*i+2, s = i;
        if (l<n && meds[l].qty < meds[s].qty) 
            s=l;
        if (r<n && meds[r].qty < meds[s].qty) 
            s=r;
        if (s==i) 
            break;
        swap(meds[i], meds[s]); 
        i=s;
    }
}
void insertMed() 
{
    string name = readLinePrompt("Medicine name: ");
    cout << "Quantity: "; 
    int q; 
    cin >> q; 
    clearCin();
    meds.push_back({name,q});
    heapUpMed(meds.size()-1);
    cout << "Inserted.\n";
}
void showMinMed() 
{ 
    if (meds.empty())
    { 
        cout << "No medicines.\n"; 
        return; 
    } 
    cout << "Min quantity medicine: " << meds[0].name << " (" << meds[0].qty << ")\n"; 
}

void removeMinMed() 
{ 
    if (meds.empty())
    { 
        cout << "No medicines.\n"; 
        return; 
    } 
    cout << "Removing: " << meds[0].name << '\n'; meds[0]=meds.back(); 
    meds.pop_back(); 
    if(!meds.empty()) 
        heapDownMed(0); 
}

void showAllMeds() 
{ 
    if (meds.empty())
    { 
        cout << "No medicines.\n"; 
        return; 
    } 
    cout << "Medicines (heap order):\n"; 
    for (auto &m:meds) 
        cout<<m.name<<" ("<<m.qty<<")\n"; 
}

void loadMeds(const string &fn="meds.txt") 
{ 
    meds.clear(); 
    ifstream in(fn); 
    if(!in) 
        return; 
    string line; 
    while(getline(in,line))
    { 
        if(line.empty())
            continue; 
        stringstream ss(line); 
        string n; 
        int q; 
        getline(ss,n,'|'); ss>>q; 
        meds.push_back({n,q}); 
    } 
    for (int i=(int)meds.size()/2; i>=0; --i) 
        heapDownMed(i);
}
void saveMeds(const string &fn="meds.txt") 
{ 
    ofstream out(fn); 
    for (auto &m:meds) 
        out<<m.name<<'|'<<m.qty<<'\n'; 
    out.close(); 
}

/* -------------------- PATIENT PRIORITY QUEUE (based on severity) -------------------- */
struct PriPatient 
{
    int id; 
    string name; 
    int severity;
    string prob;
};

struct PriComp 
{ 
    bool operator()(const PriPatient &a, const PriPatient &b) const 
    { 
        return a.severity < b.severity; 
    } 
}; 
priority_queue<PriPatient, vector<PriPatient>, PriComp> patientPQ;

void pushPriorityPatient() 
{
    PriPatient p;
    cout << "Patient id: "; 
    cin >> p.id; 
    clearCin();
    p.name = readLinePrompt("Name: ");
    cout << "Severity (1-100): "; 
    cin >> p.severity; 
    clearCin();
    p.prob = readLinePrompt("Problem: ");
    patientPQ.push(p);
    cout << "Added to priority queue.\n";
}
void popPriorityPatient() 
{
    if (patientPQ.empty()) 
    { 
        cout << "No priority patients.\n"; 
        return; 
    }
    auto p = patientPQ.top(); 
    patientPQ.pop();
    cout << "Treating (priority): " << p.name << " (id:" << p.id << ", severity:" << p.severity << ")\n";
}
void showPriorityQueue() 
{
    if (patientPQ.empty()) 
    { 
        cout << "No priority patients.\n"; 
        return; 
    }
    auto copy = patientPQ;
    cout << "Priority patients (high->low):\n";
    while (!copy.empty()) 
    { 
        auto p = copy.top(); 
        copy.pop(); 
        cout << p.name << " (id:" << p.id << ", sev:" << p.severity << ")\n"; 
    }
}

/* -------------------- GRAPH (Weighted adjacency list) -------------------- */
const int MAX_D = 20;
int depN = 4;
vector<string> depNames = {"OPD","Emergency","Pharmacy","ICU"};
vector<vector<int>> adjW; 
void initGraph(int n=4) 
{
    depN = n;
    adjW.assign(MAX_D, vector<int>(MAX_D, 0));
    if ((int)depNames.size() < depN) 
        depNames.resize(depN);
}

void loadGraph(const string &fn="graph.txt") 
{
    ifstream in(fn); 
    if(!in) 
        return;
    depNames.clear(); 
    int n; 
    in >> n;
    depN = n;
    string tmp; 
    getline(in,tmp);
    for (int i=0;i<depN;i++) 
    { 
        string nm; 
        getline(in,nm);
        depNames.push_back(nm);
    }
    adjW.assign(MAX_D, vector<int>(MAX_D, 0));
    for (int i=0;i<depN;i++) 
        for (int j=0;j<depN;j++) 
            in >> adjW[i][j];
    in.close();
}
void saveGraph(const string &fn="graph.txt") 
{
    ofstream out(fn);
    out << depN << '\n';
    for (int i=0;i<depN;i++) 
        out << depNames[i] << '\n';
    for (int i=0;i<depN;i++) 
    { 
        for (int j=0;j<depN;j++) 
            out << adjW[i][j] << ' '; out << '\n'; 
    }
    out.close();
}

void showGraph() 
{
    cout << "Adjacency matrix (weights, 0=no-edge):\n  ";
    for (int i=0;i<depN;i++) 
        cout << i << ' ';
    cout << '\n';
    for (int i=0;i<depN;i++) {
        cout << i << ' ';
        for (int j=0;j<depN;j++) 
            cout << adjW[i][j] << ' ';
        cout << '\n';
    }
    cout << "Departments:\n";
    for (int i=0;i<depN;i++) 
        cout << i << ". " << depNames[i] << '\n';
}

void addEdgeGraph() 
{
    showGraph();
    int u,v,w; 
    cout << "Enter from to weight (u v w): "; 
    cin >> u >> v >> w; 
    clearCin();
    if (u>=0 && u<depN && v>=0 && v<depN)
    {
        adjW[u][v] = w; 
        adjW[v][u] = w; 
        cout << "Added.\n";
    } 
    else 
        cout << "Invalid.\n";
}

void BFS(int start) 
{
    vector<int> vis(depN, 0);
    queue<int>q; 
    q.push(start); 
    vis[start]=1;
    cout << "BFS: ";
    while (!q.empty()) 
    {
        int u = q.front(); 
        q.pop(); 
        cout << depNames[u] << " ";
        for (int v=0; v<depN; ++v) 
            if (adjW[u][v] && !vis[v]) 
            { 
                vis[v]=1;
                q.push(v); 
            }
    }
    cout << '\n';
    printComplexity("BFS", "O(V+E)", "O(V)");
}

void DFS_util(int u, vector<int>&vis) 
{
    vis[u]=1; 
    cout<<depNames[u]<<" ";
    for (int v=0; v<depN; ++v) 
        if (adjW[u][v] && !vis[v]) 
            DFS_util(v, vis);
}
void DFS(int start) 
{
    vector<int> vis(depN,0);
    cout << "DFS: ";
    DFS_util(start, vis);
    cout << '\n';
    printComplexity("DFS", "O(V+E)", "O(V)");
}

void dijkstra(int src) 
{
    const int INF = INT_MAX/4;
    vector<int> dist(depN, INF), par(depN, -1);
    dist[src]=0;
    for (int i=0;i<depN;i++) 
    {
        int u=-1, best=INF;
        for (int j=0;j<depN;j++) 
            if (dist[j]<best && dist[j]>=0) 
            { 
                best = dist[j]; u=j; 
            }
        if (u==-1) 
            break;
        // relax neighbors
        for (int v=0; v<depN; ++v) 
            if (adjW[u][v]) 
            {
                if (dist[u] + adjW[u][v] < dist[v]) 
                { 
                    dist[v] = dist[u] + adjW[u][v]; 
                    par[v] = u; 
                }
            }
        dist[u] = best; // ensure correct
    }
    printComplexity("Dijkstra(O(V^2))", "O(V^2)", "O(V)");
    cout << "Shortest distances from " << depNames[src] << ":\n";
    for (int i=0;i<depN;i++) 
    {
        if (dist[i]>=INF) 
            cout << depNames[i] << ": INF\n";
        else 
        {
            cout << depNames[i] << ": " << dist[i] << " (path: ";
            // reconstruct path
            vector<int> path; 
            int cur=i;
            while (cur!=-1) 
            { 
                path.push_back(cur); 
                cur = par[cur]; 
            }
            reverse(path.begin(), path.end());
            for (size_t k=0;k<path.size();++k) 
            { 
                cout<<depNames[path[k]]; 
                if (k+1<path.size()) 
                    cout<<"->"; 
            }
            cout << ")\n";
        }
    }
}

void prim() 
{
    const int INF = INT_MAX/4;
    vector<int> key(depN, INF), parent(depN, -1); 
    vector<bool> inMST(depN,false);
    key[0] = 0;
    for (int count=0; count<depN; ++count) 
    {
        int u=-1, best=INF;
        for (int v=0; v<depN; ++v) 
            if (!inMST[v] && key[v] < best) 
            { 
                best = key[v]; 
                u=v; 
            }
        if (u==-1) 
            break;
        inMST[u]=true;
        for (int v=0; v<depN; ++v) 
            if (adjW[u][v] && !inMST[v] && adjW[u][v] < key[v]) 
            {
                key[v] = adjW[u][v]; parent[v] = u;
            }
    }
    int total=0;
    cout << "MST edges (Prim):\n";
    for (int i=1;i<depN;i++) 
        if (parent[i]!=-1) 
        { 
            cout << depNames[parent[i]] << " - " << depNames[i] << " (w=" << adjW[parent[i]][i] << ")\n"; 
            total += adjW[parent[i]][i]; 
        }
    cout << "Total weight = " << total << '\n';
    printComplexity("Prim(O(V^2))", "O(V^2)", "O(V)");
}

/* -------------------- SELECTION SORT (for IDs) -------------------- */
void selectionSortIds(vector<int> &a) 
{
    int n = a.size();
    printComplexity("SelectionSort", "O(n^2)", "O(1)");
    for (int i = 0; i < n-1; ++i) 
    {
        int minIdx = i;
        for (int j = i+1; j < n; ++j) 
            if (a[j] < a[minIdx]) 
                minIdx = j;
        swap(a[i], a[minIdx]);
    }
}
void sortPatientsIdsDemo() 
{
    vector<int> ids; 
    cout << "Enter number of ids: "; 
    int n; 
    cin >> n; 
    clearCin();
    ids.resize(n);
    for (int i=0; i<n; i++) 
    { 
        cout << "id " << i+1 << ": "; 
        cin >> ids[i]; 
        clearCin(); 
    }
    selectionSortIds(ids);
    cout << "Sorted ids: ";
    for (int x:ids) 
        cout << x << ' ';
    cout << '\n';
}

/* -------------------- FILE LOAD/ SAVE for all modules -------------------- */
void loadAll() 
{
    loadDoctorsFromFile();
    loadPatientsFromFile();
    loadEmergencies();
    loadAppointments();
    loadBST();
    loadRooms();
    loadMeds();
    loadGraph();
}

void saveAll() 
{
    saveDoctorsToFile();
    savePatientsToFile();
    saveEmergencies();
    saveAppointments();
    saveBST();
    saveRooms();
    saveMeds();
    saveGraph();
}

/* -------------------- MAIN MENU & Wiring -------------------- */
void doctorMenu() 
{
    while (true) 
    {
        cout << "\n--- Doctor Module ---\n1.Add 2.Show 3.Delete 4.Update 5.Search 0.Back\nChoose: ";
        int k; cin >> k; clearCin();
        if (k==0) break;
        if (k==1) 
        { 
            addDoctor(); 
            saveDoctorsToFile(); 
        }
        else if (k==2) 
            showDoctors();
        else if (k==3) 
        { 
            deleteDoctor(); 
            saveDoctorsToFile(); 
        }
        else if (k==4) 
        { 
            updateDoctor(); 
            saveDoctorsToFile(); 
        }
        else if (k==5) 
        { 
            string s = readLinePrompt("Enter name to search: "); 
            int pos = linearSearchDoctor(s); 
            if (pos>=0) 
                cout<<"Found at index "<<pos<<"\n"; 
            else 
                cout<<"Not found.\n"; 
            }
        else cout << "Invalid.\n";
    }
}

void patientMenu() 
{
    while (true) 
    {
        cout << "\n--- Patients Module ---\n1.Add 2.Show 3.DeleteById 4.Update 5.Count 6.SortByAge 7.Reverse 0.Back\nChoose: ";
        int k; 
        cin >> k; 
        clearCin();
        if (k==0) 
            break;
        if (k==1) 
        { 
            addPatient(); 
            savePatientsToFile(); 
        }
        else if (k==2) 
            showPatients();
        else if (k==3) 
        { 
            deletePatientById(); 
            savePatientsToFile(); 
        }
        else if (k==4) 
        { 
            updatePatient(); 
            savePatientsToFile(); 
        }
        else if (k==5) 
            cout << "Count: " << countPatients() << '\n';
        else if (k==6) 
            { 
                sortPatientsByAge(); 
                savePatientsToFile(); 
            }
        else if (k==7) 
        { 
            reversePatients(); 
            savePatientsToFile(); 
        }
        else cout << "Invalid.\n";
    }
}

void emergencyMenu() 
{
    while (true) 
    {
        cout << "\n--- Emergencies (Stack) ---\n1.Push 2.Pop 3.Show 0.Back\nChoose: ";
        int k; cin >> k; clearCin();
        if (k==0) 
            break;
        if (k==1) 
        { 
            pushCase(); 
            saveEmergencies();
        }
        else if (k==2) 
        { 
            popCase(); 
            saveEmergencies(); 
        }
        else if (k==3) 
            showStack();
        else 
            cout << "Invalid.\n";
    }
}

void appointmentMenu() 
{
    while (true) 
    {
        cout << "\n--- Appointments (Queue) ---\n1.Enqueue 2.Dequeue 3.Show 0.Back\nChoose: ";
        int k; 
        cin >> k; 
        clearCin();
        if (k==0) 
            break;
        if (k==1) 
        { 
            enqueueAppointment(); 
            saveAppointments(); 
        }
        else if (k==2) 
        { 
            dequeueAppointment(); 
            saveAppointments(); 
        }
        else if (k==3) 
            showQueue();
        else 
            cout << "Invalid.\n";
    }
}

void bstMenu() 
{
    while (true) 
    {
        cout << "\n--- Patient ID BST ---\n1.Insert 2.Search 3.Inorder 0.Back\nChoose: ";
        int k; 
        cin >> k; 
        clearCin();
        if (k==0) 
            break;
        if (k==1) 
        { 
            int id; 
            cout << "Enter id: "; 
            cin >> id; clearCin(); 
            bRoot = bstInsert(bRoot, id); 
            saveBST(); cout << "Inserted.\n"; 
        }
        else if (k==2) 
        { 
            int id; 
            cout << "Enter id to search: "; 
            cin >> id; 
            clearCin(); 
            cout << (bstSearch(bRoot,id)? "Found\n":"Not found\n"); 
        }
        else if (k==3) 
        { 
            cout << "Inorder: "; 
            bstInorder(bRoot); 
            cout << '\n'; 
        }
        else cout << "Invalid.\n";
    }
}

void medsMenu() 
{
    while (true) 
    {
        cout << "\n--- Medicine Heap (Min-Heap) ---\n1.Insert 2.ShowMin 3.RemoveMin 4.ShowAll 0.Back\nChoose: ";
        int k; cin >> k; clearCin();
        if (k==0) 
            break;
        if (k==1) 
        { 
            insertMed(); 
            saveMeds(); 
        }
        else if (k==2) 
            showMinMed();
        else if (k==3) 
        { 
            removeMinMed(); 
            saveMeds(); 
        }
        else if (k==4) 
            showAllMeds();
        else 
            cout << "Invalid.\n";
    }
}

void avlMenu() 
{
    while (true) 
    {
        cout << "\n--- Room AVL Tree ---\n1.Insert 2.Inorder 0.Back\nChoose: ";
        int k; 
        cin >> k; 
        clearCin();
        if (k==0) 
            break;
        if (k==1) 
        { 
            int r; 
            cout << "Enter room number: "; 
            cin >> r; 
            clearCin(); 
            avlRoot = avlInsert(avlRoot, r); 
            saveRooms(); 
            cout << "Inserted.\n"; }
        else if (k==2) 
        { 
            cout << "Rooms inorder: "; 
            avlIn(avlRoot); 
            cout << '\n'; 
        }
        else 
            cout << "Invalid.\n";
    }
}

void graphMenu() {
    while (true) {
        cout << "\n--- Dept Graph ---\n1.AddEdge 2.Show 3.BFS 4.DFS 5.Dijkstra 6.Prim 7.EditNames 0.Back\nChoose: ";
        int k; 
        cin >> k; 
        clearCin();
        if (k==0) 
            break;
        if (k==1) 
        { 
            addEdgeGraph(); 
            saveGraph();
        }
        else if (k==2) 
            showGraph();
        else if (k==3) 
        { 
            int s; 
            cout << "Start idx: "; 
            cin >> s; 
            clearCin(); 
            if (s>=0 && s<depN) 
                BFS(s); 
            else 
                cout<<"Invalid.\n"; 
        }
        else if (k==4) 
        { 
            int s; 
            cout << "Start idx: "; 
            cin >> s; 
            clearCin(); 
            if (s>=0 && s<depN) 
                DFS(s); 
            else 
                cout<<"Invalid.\n"; 
        }
        else if (k==5) { 
            int s; 
            cout << "Source idx: "; 
            cin >> s; 
            clearCin(); 
            if (s>=0 && s<depN) 
                dijkstra(s); 
            else 
                cout<<"Invalid.\n"; 
        }
        else if (k==6) 
            prim();
        else if (k==7) {
            cout << "Current departments:\n";
            for (int i=0;i<depN;i++) 
                cout << i << ". " << depNames[i] << '\n';
            cout << "Enter number of departments: "; 
            int n; 
            cin >> n; 
            clearCin();
            depNames.clear();
            for (int i=0;i<n;i++) 
            {
                string nm = readLinePrompt("Enter name: ");
                depNames.push_back(nm);
            }
            depN = n; // reset weights to 0
            adjW.assign(MAX_D, vector<int>(MAX_D, 0));
            saveGraph();
        }
        else 
            cout << "Invalid.\n";
    }
}

void selectionMenu() 
{
    sortPatientsIdsDemo();
}

/* Priority queue menu */
void priorityMenu() 
{
    while (true) 
    {
        cout << "\n--- Patient Priority Queue (Heap) ---\n1.Add patient 2.Treat top 3.Show 0.Back\nChoose: ";
        int k; 
        cin >> k; 
        clearCin();
        if (k==0) 
            break;
        if (k==1) 
            pushPriorityPatient();
        else if (k==2) 
            popPriorityPatient();
        else if (k==3) 
            showPriorityQueue();
        else 
            cout << "Invalid.\n";
    }
}

/* Main */
int main() {
    // initial graph size
    initGraph(4);
    // try load files
    loadAll();
    cout << "Hospital Management System (Upgraded) - loaded data from files (if present)\n";
    while (true) 
    {
        cout << "\n=== Main Menu ===\n"
             << "1. Doctor Management (Array)\n"
             << "2. Patient Management (Linked List)\n"
             << "3. Emergency Cases (Stack)\n"
             << "4. Appointments (Queue)\n"
             << "5. Patient ID BST\n"
             << "6. Medicine Heap (Min-Heap)\n"
             << "7. Room AVL Tree\n"
             << "8. Hospital Dept Graph\n"
             << "9. Linear Search (Doctors)\n"
             << "10. Selection Sort (IDs)\n"
             << "11. Patient Priority Queue (Heap)\n"
             << "0. Exit\nChoose: ";
        int ch; cin >> ch; clearCin();
        if (ch == 0) 
        { 
            cout << "Saving data... "; 
            saveAll(); 
            cout << "Saved. Exit.\n"; 
            break; 
        }
        if (ch == 1) doctorMenu();
        else if (ch == 2) patientMenu();
        else if (ch == 3) emergencyMenu();
        else if (ch == 4) appointmentMenu();
        else if (ch == 5) bstMenu();
        else if (ch == 6) medsMenu();
        else if (ch == 7) avlMenu();
        else if (ch == 8) graphMenu();
        else if (ch == 9) 
        {
            string s = readLinePrompt("Enter doctor name to search: ");
            int pos = linearSearchDoctor(s);
            if (pos >= 0) cout << "Found at index " << pos << '\n'; else cout << "Not found.\n";
        }
        else if (ch == 10) selectionMenu();
        else if (ch == 11) priorityMenu();
        else cout << "Invalid choice.\n";
    }
    return 0;
}
