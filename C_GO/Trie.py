class TrieNode:
    def __init__(self):
        self.child=[None]*26
        self.cntEnd=0

class Trie:
    def __init__(self):
        self.root=TrieNode()


    def insert(self,word):
        node=self.root
        for ch in word:
            index=ord(ch)-ord('a')
            if node.child[index] is None:
                node.child[index]=TrieNode()
            
            node=node.child[index]

        node.cntEnd+=1



    def countWord(self,word):
        node=self.root
        for ch in word:
            index=ord(ch)-ord('a')
            if node.child[index] is None:
                return 0
            node=node.child[index]
        return node.cntEnd

    def search(self,word):
        node=self.root
        for ch in word:
            index=ord(ch)-ord('a')
            if not node.child[index]:
                return False
            node=node.child[index]
        return True

    
        
            