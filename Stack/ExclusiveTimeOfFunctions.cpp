#include <iostream>
#include <sstream>
#include <stack>

struct Log {
    public:
        int id;
        bool isStart;
        int time;

        void print()
        {
            cout << "Log : " << id << ", " 
                 << (isStart ? "Start, " : "End, ") 
                 << time << endl;
        }
};

class Solution {
public:
    struct Log tokenizeLog(const string log)
    {
        Log l;
        string token;
        stringstream ss(log);
        int i = 0;

        while (getline(ss, token, ':'))
        {
            if (i == 0) l.id = stoi(token);
            else if (i == 1) l.isStart = token == "start";
            else l.time = stoi(token) + (l.isStart ? 0 : 1);
            i++;
        }
        //l.print(); //! DEBUG
        return l;
    }

    vector<int> exclusiveTime(int n, vector<string>& logs) {
        vector<int> resultSums(n, 0);
        stack<Log> stackLogs;

        //! Tracking the last end time will help us 
        //! manage summing log events interrupted by other logs
        int last = -1;
        int i = 0;
        while(i < logs.size())
        {
            //! Get the log ahead
            Log logNow = tokenizeLog(logs[i]);

            //! `Case 1`: Starting a new log event
            if (stackLogs.empty())
            {
                stackLogs.push(logNow);
                // This function has not been interrupted
                last = -1;
                i++; continue;
            }

            Log logStart = stackLogs.top();

            //! `Case 2`: Log matches the same event type as top of stack
            if (logNow.id == logStart.id && logNow.isStart == false)
            {
                stackLogs.pop();
                if (last != -1)
                    resultSums[logStart.id] += logNow.time - last;
                else
                    resultSums[logStart.id] += logNow.time - logStart.time;
                    
                //! Track this most recent log event ended at time
                last = logNow.time;
            }
            //!`Case 3`: We are interrupting an existing one for another
            else
            {
                if (last != -1)
                    resultSums[logStart.id] += logNow.time - last;
                else
                    resultSums[logStart.id] += logNow.time - logStart.time;

                stackLogs.push(logNow);
                //! This current function has not been interrupted
                last = -1;
            }
            i++;
        }
    
        return resultSums;
    }
};
