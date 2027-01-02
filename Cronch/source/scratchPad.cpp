/***************************************************************************
*
*      Title: ScratchPad
*
*      Author: Cavan Ray Theiss
*
*      Description: Using this as a place to work on general code before
*      adding it to the specific files
*      
***************************************************************************/

/***************************************************************************
*
*      Open file in binary mode
*      
***************************************************************************/


// input: file name
// output: Vector of bytes

std::vector<std::byte> fileReader(const std::string& fileToOpen){
    
    std::ifstream file(fileToOpen, std::ios::binary | std::ios::ate);
    if(!file) throw std::runtime_error("Cannot open file");

    auto size = file.tellg();
    if (size < 0) throw std::runtime_error("Cannot determine file size");
    file.seekg(0, std::ios::beg);

    std::vector<std::byte> fileInBytes(static_cast<size_t>(size));
    file.read(
                reinterpret_cast<char*>(fileInBytes.data()), 
                static_cast<std::streamsize>(size)
        );
    fileInBytes.resize(file.gcount()); // in case of short read
    
    return fileInBytes;
}

/***************************************************************************
*
*      Count frequencies
*      
***************************************************************************/
// input: vector of bytes
// output: array of frequencies

std::array<size_t, 256> frequencyMappin(const std::vector<std::byte>& fileInBytes){

    std::array<size_t, 256> freq{}; // zero-initialized
    for (auto smolByte : fileInBytes)
        ++freq[std::to_integer<size_t>(smolByte)];
    return freq;
}

/***************************************************************************
*
*      Structure for each node on the huffman tree
*      
***************************************************************************/

// input: a byte from vector list and a matching int from array
// output: structure that tracks original byte, eventual ID, connections to 
//         other nodes

struct treeNode{

    bool isLeaf = false;
    size_t freq; // frequency weight (for building the tree)
    std::byte ogNumber; // only needed for leaves, internal nodes don't have an original byte
    // replacing with a table
    uint32_t nodeID = 0; 
    treeNode* left = nullptr;
    treeNode* right = nullptr;

    // Default constructor
    treeNode() : isLeaf(false), ogNumber(0), freq(0), left(nullptr), right(nullptr) {}

    // Leaf node constructor
    treeNode(std::byte oG, size_t oGFreq) : isLeaf(true), freq(oGFreq), ogNumber(oG), left(nullptr), right(nullptr) {}

    // Internal node constructor
    treeNode(treeNode* leftChild, treeNode* rightChild) : isLeaf(false), freq(leftChild->freq + rightChild->freq), ogNumber(0), left(leftChild), right(rightChild){}

    // Prevent accidental copying
    treeNode(const treeNode&) = delete;
    treeNode& operator=(const treeNode&) = delete;

    // Recursive destructor - will call on root and then it spreads down the legs
    ~treeNode(){
        delete left;
        delete right;
    }
};

/***************************************************************************
*
*      Comparator for priority queue
*      
***************************************************************************/

// input: pointers to two nodes in the huffman tree
// output: true or false whether the first pointer frequency is smaller

struct compareFreq{

    bool operator()(treeNode* a, treeNode* b) const{ 
        return a->freq > b->freq;
    }
};

/***************************************************************************
*
*      Build tree
*      
***************************************************************************/

// input: a list of frequencies - position in array equals the byte represented
// output: once the tree has been built, it returns a pointer to the final base node

treeNode* treeBuilder(const std::array<size_t, 256>& frequencyMap){
    
    std::priority_queue<treeNode*, std::vector<treeNode*>, compareFreq> nodeList;
    
    for(size_t i = 0; i < frequencyMap.size(); i++){
        size_t freq = frequencyMap[i];
        if(freq > 0){
            nodeList.push(new treeNode(static_cast<std::byte>(i), freq));
        }
    }

    if(nodeList.empty())
        return nullptr;
    
    while(nodeList.size() > 1){

        treeNode* leftChild = nodeList.top();
        nodeList.pop();

        treeNode* rightChild = nodeList.top();
        nodeList.pop();

        treeNode* parent = nullptr;

        try{
            parent = new treeNode(leftChild, rightChild);
        }catch (...) {
            delete leftChild;
            delete rightChild;
            throw;
        }

        nodeList.push(parent);
        
    }
    
    return nodeList.top();
        
}

/***************************************************************************
*
*     build node ID code table
*      
***************************************************************************/

// input: 
//           currentNode - pointer to *initially* the top of Huffman tree
//    currentCode - Temporary vector that tracks the bits as we traverse the tree
//      codeTable - The final lookup table where each byte's completed Huffman code is stored
//
// output: the variables will be passed 

/*
NOTE for function call:

both currentCode & codeTable will need to be initialized right before use

std::array<std::vector<bool>, 256> codeTable;
std::vector<bool> currentCode;

buildCodeTable(currentNode, currentCode, codeTable);

*/

void buildCodeTable(treeNode* currentNode, std::vector<bool>& currentCode, std::array<std::vector<bool>, 256>& codeTable){

    /*
    TEMP NOTES - Will remove later - steps for building a ID code table

        1. Understand how table will work
            traversing tree from top to each node, record the paths taken
            Left = 0 (false), Right = 1 (true)
            The job of buildCodeTable() is to record the paths for the 
            whole tree
            
        2. What each variable does
            - currentNode: The node you're currently examining. 
                  Initially, this is the top of the tree.
                  
            - currentCode: Your temporary record of the path you've taken.
            
            - codeTable: Your permanent record of the completed codes.

            one important detail: as the function recurses, the node 
            parameter should represent the current node, not always 
            the original root.
            
        3. How the recursion works broken into four operations.
        
            A: Check whether the current node is a leaf

                we already have an isLeaf variable in the treeNode structure.
                If it is a leaf, we've reached an original byte, meaning the 
                path we've collected is its Huffman code.
                we can use the byte value to find its position in the table:

                std::to_integer<size_t>(currentNode->ogNumber)

                That gives us the index.
                
            B: Save the code

                Once we've reached a leaf, the assignment concept is simply:

                codeTable[index] = currentCode;

                This copies the completed path into the appropriate table entry.

            C: Travel left and right

                For the left child, append a zero:

                currentCode.push_back(false);

                Then recursively explore the left child.

                For the right child, append a one:

                currentCode.push_back(true);

                Then recursively explore the right child.
                
            D:
            
        4.
        5.
    
    */
    
}

/***************************************************************************
*
*      create file for saving compiled data
*      
***************************************************************************/

// input: file name to save as
// output: returns the output stream

 std::ofstream createFile(const std::string& fileName){

    std::ofstream file(
        fileName,
        std::ios::binary | std::ios::out | std::ios::trunc
    );

    if(!file)
        throw std::runtime_error("Unable to create output file");

    return file;
}

/***************************************************************************
*
*      Write header to file (already counted frequencies)
*      
***************************************************************************/

// input: frequency map & file name for compressed data
// output: changes saved in file, void output

void writeHeader(const std::vector<std::byte>& fileInBytes, std::ofstream& compressedFile){
  
}

/***************************************************************************
*
*      Write original binary data to file but replace each original with 
*      new IDs created with tree
*      
***************************************************************************/

// input: original binary vector list & file name for compressed data
// output: changes saved in file, void output

void writeBodyAsIDs(const std::vector<std::byte>& originalData, std::ofstream& compressedFile){
  
}

// fillInFile() & writeFooter won't be needed, it can be a part of writeBodyAsIDs()
// removing both for now
