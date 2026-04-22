#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    Node* next;
    Node(int v=0): val(v), next(nullptr) {}
};

struct LinkedList {
    Node* head; // first element
    int len;

    LinkedList(): head(nullptr), len(0) {}

    // build from input array; uses dynamic allocation
    void initialize() {
        int n; if (scanf("%d", &n) != 1) return;
        int* a = new int[n];
        for (int i = 0; i < n; ++i) scanf("%d", &a[i]);
        head = nullptr; len = 0;
        Node* tail = nullptr;
        for (int i = 0; i < n; ++i) {
            Node* cur = new Node(a[i]);
            if (!head) head = cur;
            else tail->next = cur;
            tail = cur;
            ++len;
        }
        delete[] a;
    }

    // helper: get pointer to i-th node (1-based), and its prev
    pair<Node*, Node*> get_with_prev(int i) {
        Node* prev = nullptr; Node* cur = head; int idx = 1;
        while (cur && idx < i) { prev = cur; cur = cur->next; ++idx; }
        if (idx == i) return {cur, prev};
        return {nullptr, prev};
    }

    // insert x after i-th element (1-based). If i==0 (not expected), insert at beginning
    void insert(int i, int x) {
        if (i <= 0) {
            Node* nd = new Node(x);
            nd->next = head; head = nd; ++len; return;
        }
        auto pr = get_with_prev(i);
        Node* node_i = pr.first;
        if (!node_i) return; // invalid i; per problem, assume valid
        Node* nd = new Node(x);
        nd->next = node_i->next;
        node_i->next = nd;
        ++len;
    }

    // delete i-th element
    void erase(int i) {
        if (i <= 0 || i > len) return;
        Node* prev = nullptr; Node* cur = head; int idx = 1;
        while (cur && idx < i) { prev = cur; cur = cur->next; ++idx; }
        if (!cur) return;
        if (prev) prev->next = cur->next; else head = cur->next;
        delete cur; --len;
    }

    // swap adjacent odd/even positions in-place, O(1) extra space
    void swap_adjacent() {
        Node* dummy = new Node(0);
        dummy->next = head;
        Node* prev = dummy;
        while (prev->next && prev->next->next) {
            Node* a = prev->next;      // 2k-1
            Node* b = a->next;         // 2k
            a->next = b->next;
            b->next = a;
            prev->next = b;
            prev = a;
        }
        head = dummy->next;
        delete dummy;
    }

    // move first i elements back by x positions within the prefix of length i+x
    // Equivalent to rotating the first K = i + x nodes left by i.
    void moveback(int i, int x) {
        if (i <= 0 || x <= 0) return;
        if (i > len) return;
        int K = i + x;
        if (K > len) return;

        int rot = i % K; // rotate left by i within first K
        if (rot == 0) return;

        // Find aTail = rot-th node, bHead = rot+1-th node, bTail = K-th node, and kNext = (K+1)-th
        Node* aTail = head; // will move to rot-th
        for (int t = 1; t < rot; ++t) aTail = aTail->next;
        Node* bHead = aTail->next;

        Node* bTail = bHead;
        for (int t = rot + 1; t < K; ++t) bTail = bTail->next;
        Node* kNext = bTail->next;

        // Rewire: bTail -> head (A head), aTail -> kNext, head -> bHead
        bTail->next = head;
        aTail->next = kNext;
        head = bHead;
    }

    int query(int i) {
        if (i <= 0 || i > len) return 0;
        Node* cur = head; int idx = 1;
        while (cur && idx < i) { cur = cur->next; ++idx; }
        return cur ? cur->val : 0;
    }

    void printAll() {
        Node* cur = head; bool first = true;
        while (cur) {
            if (!first) printf(" ");
            printf("%d", cur->val);
            first = false; cur = cur->next;
        }
        printf("\n");
    }

    void ClearMemory() {
        Node* cur = head;
        while (cur) { Node* nxt = cur->next; delete cur; cur = nxt; }
        head = nullptr; len = 0;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    LinkedList List;
    int m, op, i, x;
    List.initialize();
    if (scanf("%d", &m) != 1) { List.ClearMemory(); return 0; }
    while (m--) {
        scanf("%d", &op);
        if (op == 1) {
            scanf("%d%d", &i, &x);
            List.insert(i, x);
        } else if (op == 2) {
            scanf("%d", &i);
            List.erase(i);
        } else if (op == 3) {
            List.swap_adjacent();
        } else if (op == 4) {
            scanf("%d%d", &i, &x);
            List.moveback(i, x);
        } else if (op == 5) {
            scanf("%d", &i);
            printf("%d\n", List.query(i));
        } else if (op == 6) {
            List.printAll();
        }
    }
    List.ClearMemory();
    return 0;
}
