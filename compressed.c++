#include <bits/stdc++.h>
using namespace std;

struct Node
{
    bool isEnd;
    map<string, Node *> child;

    Node()
    {
        isEnd = false;
    }
};

class CompressedTrie
{
public:
    Node *root;

    CompressedTrie()
    {
        root = new Node();
    }

    int commonPrefixLen(string a, string b)
    {
        int i = 0;
        while (i < a.size() && i < b.size() && a[i] == b[i])
            i++;
        return i;
    }

    void insert(string word)
    {
        Node *node = root;

        while (true)
        {
            bool found = false;

            for (auto &it : node->child)
            {
                string edge = it.first;
                Node *nxt = it.second;

                int len = commonPrefixLen(edge, word);

                if (len == 0)
                    continue;

                found = true;

                if (len == edge.size())
                {
                    word = word.substr(len);
                    node = nxt;
                    break;
                }

                string oldEdge = edge.substr(len);
                string newEdge = word.substr(len);

                Node *splitNode = new Node();

                splitNode->child[oldEdge] = nxt;

                node->child.erase(edge);
                node->child[edge.substr(0, len)] = splitNode;

                if (newEdge.size() > 0)
                    splitNode->child[newEdge] = new Node();

                splitNode->isEnd = false;

                if (newEdge.size() == 0)
                    splitNode->isEnd = true;

                return;
            }

            if (!found)
            {
                node->child[word] = new Node();
                node->child[word]->isEnd = true;
                return;
            }
        }
    }

    bool search(string word)
    {
        Node *node = root;

        while (true)
        {
            bool found = false;

            for (auto &it : node->child)
            {
                string edge = it.first;
                Node *nxt = it.second;

                int len = commonPrefixLen(edge, word);

                if (len == 0)
                    continue;

                if (len == edge.size())
                {
                    word = word.substr(len);
                    node = nxt;
                    found = true;
                    break;
                }
                else
                {
                    return false;
                }
            }

            if (!found)
                break;
        }

        return word.empty() && node->isEnd;
    }
};

int main()
{
    CompressedTrie ct;

    ct.insert("car");
    ct.insert("card");
    ct.insert("care");
    ct.insert("cat");

    cout << ct.search("car") << endl;
    cout << ct.search("card") << endl;
    cout << ct.search("care") << endl;
    cout << ct.search("cat") << endl;
    cout << ct.search("cap") << endl;

    return 0;
}