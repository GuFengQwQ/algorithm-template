#include<bits/stdc++.h>
using namespace std;


struct TreeNode{
    TreeNode *lchild,*rchild,*parent;
    int count,size,key,height;
    TreeNode(int value):lchild(NULL),rchild(NULL),parent(NULL),count(1),size(1),key(value),height(1){}
};

class AVL_Tree{
    public:
    TreeNode* rt;

    AVL_Tree():rt(NULL){}

    int calcHeight(TreeNode* root)
    {
        if(root->lchild==NULL&&root->rchild==NULL) return 1;
        else if(root->lchild==NULL) return root->rchild->height+1;
        else if(root->rchild==NULL) return root->lchild->height+1;
        else return max(root->lchild->height,root->rchild->height)+1;
    }

    int calcBF(TreeNode* root)
    {
        return (root->lchild!=NULL?root->lchild->height:0)-(root->rchild!=NULL?root->rchild->height:0);
    }
    
    int getmax(TreeNode* root)
    {
        while(root->rchild!=NULL) root=root->rchild;
        return root->key;
    }
    
    int getmin(TreeNode* root)
    {
        while(root->lchild!=NULL) root=root->lchild;
        return root->key;
    }

    bool search(TreeNode *root,int val)
    {
        if(root==NULL) return false;
        if(root->key==val) return true;
        if(root->key>val) return search(root->lchild,val);
        if(root->key<val) return search(root->rchild,val);
    }
    
    int calcSize(TreeNode* root)
    {
        return root->count+(root->lchild!=NULL?root->lchild->size:0)+(root->rchild!=NULL?root->rchild->size:0);
    }

    TreeNode* add(TreeNode* root,int val)
    {
        if(root==NULL) return new TreeNode(val);
        if(root->key==val) root->count++;
        else if(root->key>val) root->lchild=add(root->lchild,val),root->lchild->parent=root;
        else if(root->key<val) root->rchild=add(root->rchild,val),root->rchild->parent=root;
        root->height=calcHeight(root);
        //LL型,右旋
        if(calcBF(root)==2)
        {
            //LR型,先左旋
            if(calcBF(root->lchild)==-1)
            {
                root->lchild=rotateLeft(root->lchild);
            }
            root=rotateRight(root);
        }//RR型,左旋
        else if(calcBF(root)==-2)
        {
            //RL型,先右旋
            if(calcBF(root->rchild)==1)
            {
                root->rchild=rotateRight(root->rchild);
            }
            root=rotateLeft(root);
        }
        root->size=calcSize(root);
        return root;
    }
    
    TreeNode* findMinNode(TreeNode* root)
    {
        while(root->lchild!=NULL) root=root->lchild;
        return root;
    }
    
    TreeNode* findMaxNode(TreeNode* root)
    {
        while(root->rchild!=NULL) root=root->rchild;
        return root;
    }
    
    TreeNode* remove(TreeNode* root,int val)
    {
        if(root==NULL) return root;
        if(root->key>val) root->lchild=remove(root->lchild,val);
        else if(root->key<val) root->rchild=remove(root->rchild,val);
        else
        {
            if(root->count>1) root->count--;
            else
            {
                if(root->lchild==NULL)
                {
                    TreeNode* temp=root->rchild;
                    delete root;
                    return temp;
                }else if(root->rchild==NULL)
                {
                    TreeNode* temp=root->lchild;
                    delete root;
                    return temp;
                }else
                {
                    TreeNode* successor=findMinNode(root->rchild);
                    root->count=successor->count;
                    root->key=successor->key;
                    successor->count=1;
                    root->rchild=remove(root->rchild,successor->key);
                }
            }
        }
        root->size=calcSize(root);
        return root;
    }

    TreeNode* rotateLeft(TreeNode* root)
    {
        TreeNode *oldRoot=root,*newRoot=root->rchild,*parent=root->parent;
        //newRoot替换oldRoot
        if(parent!=NULL)
        {
            if(oldRoot->key>parent->key) parent->rchild=newRoot;
            else parent->lchild=newRoot;
        }
        newRoot->parent=parent;
        //重新组装newRoot(newRoot左子树给oldRoot的右子树)
        oldRoot->rchild=newRoot->lchild;
        if(newRoot->lchild!=NULL) newRoot->lchild->parent=oldRoot;
        //oldRoot为newRoot左子树
        newRoot->lchild=oldRoot;
        oldRoot->parent=newRoot;
        oldRoot->height=calcHeight(oldRoot);
        newRoot->height=calcHeight(newRoot);
        oldRoot->size=calcSize(oldRoot);
        newRoot->size=calcSize(newRoot);
        return newRoot;
    }
    
    TreeNode* rotateRight(TreeNode* root)
    {
        TreeNode *oldRoot=root,*newRoot=root->lchild,*parent=root->parent;
        //newNode替换oldRoot
        if(parent!=NULL)
        {
            if(oldRoot->key>parent->key) parent->rchild=newRoot;
            else parent->lchild=newRoot;
        }
        newRoot->parent=parent;
        //重新组装newRoot(newRoot右子树给oldRoot的左子树)
        oldRoot->lchild=newRoot->rchild;
        if(newRoot->rchild!=NULL) newRoot->rchild->parent=oldRoot;
        //oldRoot为newRoot右子树
        newRoot->rchild=oldRoot;
        oldRoot->parent=newRoot;
        oldRoot->height=calcHeight(oldRoot);
        newRoot->height=calcHeight(newRoot);
        oldRoot->size=calcSize(oldRoot);
        newRoot->size=calcSize(newRoot);
        return newRoot;
    }

    void TraverseMid(TreeNode* root)
    {
        if(root==NULL) return;
        TraverseMid(root->lchild);
        cout << root->key << " ";
        TraverseMid(root->rchild);
    }
};

int main()
{
    int n;cin >> n;
    AVL_Tree tr;
    srand((unsigned)time(NULL));
    for(int i=1;i<=n;i++)
    {
        tr.rt=tr.add(tr.rt,rand()%(n*10));
    }
    tr.TraverseMid(tr.rt);
    cout << endl;
}