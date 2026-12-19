/*!
 * `Amortized Solution`
 * We always queue up new elements on stack 1
 * We always pull from stack2 
 * No need to move things around until we try to pull from stack 2 and it's empty
 * In this way, the average cost of all operations is O(1) 
 */
class MyQueue {
public:
    MyQueue() {
        
    }

    void push(int x) {
        m_stack1.push(x);
    }
    
    int pop() {
        int result = this->peek();
        m_stack2.pop();
        return result;
    }
    
    int peek() {
        //! Case 1: we already have loaded queue in place
        if (m_stack2.empty() == false)
            return m_stack2.top();

        //! Case 2: Reload the queue
        while(m_stack1.empty() == false) {
            m_stack2.push(m_stack1.top());
            m_stack1.pop();
        }
        return m_stack2.top();
    }
    
    bool empty() {
        return (
            m_stack1.empty() && 
            m_stack2.empty()
        );
    }

    private:
    stack<int> m_stack1;
    stack<int> m_stack2;
};

/**
 * Your MyQueue object will be instantiated and called as such:
 * MyQueue* obj = new MyQueue();
 * obj->push(x);
 * int param_2 = obj->pop();
 * int param_3 = obj->peek();
 * bool param_4 = obj->empty();
 */
