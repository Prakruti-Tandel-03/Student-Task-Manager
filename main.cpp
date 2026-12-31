#include <iostream>
#include <vector>
#include <string>
#include <fstream>
using namespace std;
struct Task
{
  string title;
  string status;
};
vector<Task> tasks;
void savetasks()
{
    ofstream file("tasks.txt");
    for(int i=0;i<tasks.size();i++)
    {
        file<<tasks[i].title<<endl;
        file<<tasks[i].status<<endl;
    }
    file.close();
    cout<<"tasks saved successfully!\n";
}
void loadtasks()
{
    ifstream file("tasks.txt");
    Task t;
    while(getline(file, t.title))
    {
        getline(file, t.status);
        tasks.push_back(t);
    }
    file.close();
}
void addtask()
{
    Task t;
    cout<<"enter task name: ";
    getline(cin>>ws,t.title);
    t.status ="Pending";
    tasks.push_back(t);
    cout<<"task added successfully! \n";
    savetasks();
    
}
void displaytask()
{
    if(tasks.empty())
    {
        cout<<"no tasks available!! \n";
        return;
    }
    cout<<"\nYour Tasks:\n";
    for(int i=0;i<tasks.size();i++)
    {
        cout<<i+1<<". ";
        cout<<tasks[i].title;
        cout<<" - "<<tasks[i].status<<endl;
    }
}
void searchtask()
{
    if(tasks.empty())
    {
        cout<<"no tasks available:"<<endl;
        return;
    }
    string search;
    int found=0;
    cout<<"enter task name to search:"<<endl;
    getline(cin>>ws, search);
    for(int i=0;i<tasks.size();i++)
    {
        if(tasks[i].title==search)
        {
            cout<<"task found\n";
            cout<<"title:"<<tasks[i].title<<endl;
            cout<<"status:"<<tasks[i].status<<endl;
            found=1;
            break;
        }
    }
    if(found==0)
    {
        cout<<"task not found!\n";
    }
}
void completedtask()
{
    int num;
    displaytask();
    if(tasks.empty())
    {
        return;
    }
    cout<<"enter task number to mark it as completed:"<<endl;
    cin>>num;
    if(num>=1 && num<=tasks.size())
    {
        tasks[num-1].status="completed";
        cout<<"task marked as completed!\n";
        savetasks();
    }
    else
    {
        cout<<"invalid task number!\n";
    }
}
void deletetask()
{
    int num;
    displaytask();
    if(tasks.empty())
    {
        return;
    }
    cout<<"enter task number to delete:\n";
    cin>>num;
    if(num>=1 && num<=tasks.size())
    {
        tasks.erase(tasks.begin() + num-1);
        cout<<"task deleted successfully!\n";
        savetasks();
    }
    else
    {
        cout<<"invalid task number!\n";
    }
}
int main()
{
    loadtasks();
    int choice;
    do{
        cout<<"\n STUDENT TASK MANAGER \n";
        cout<<"1. Add task\n";
        cout<<"2. display task\n";
        cout<<"3. search task\n";
        cout<<"4. mark tasks as completed\n";
        cout<<"5. delete a task\n";
        cout<<"6. exit\n";
        cout<<"enter your choice:";
        cin>>choice;
        switch(choice)
        {
            case 1:
               addtask();
               break;
            case 2:
               displaytask();
               break;
            case 3:
               searchtask();
               break;
            case 4:
               completedtask();
               break;
            case 5:
               deletetask();
               break;
            case 6:
               cout<<"thank you for using the application!\n";
               break;
            default:
               cout<<"invalid choice!\n";
            
        }
    }while(choice!=6);
    return 0;
}
