//
//  main.cpp
//  Robot-Path-Planning
//
//  Created by helen on 2026/12/20.
//

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <queue>
#include <utility>

using namespace std;

int main() {
    char grid[10][10];
    //char move;
    int robotrow;
    int robotcol;
    int endrow;
    int endcol;
    int obstacleCount;
    int obstacleRow;
    int obstacleCol;
    int count;
    
    count=0;
    //int nextrow;
    //int nextcol;
    
    srand(static_cast<unsigned int>(time(0)));
    queue<pair<int,int>>positions;
    pair<int,int>parent[10][10];
    pair<int,int>current;
    
    //ask the user to inout the staring and endingd point
    cout<<"select the starting row for the robot(0-9)";
    cin>>robotrow;
    cout<<"select the starting colum for the robot(0-9)";
    cin>>robotcol;
    
    while (robotrow>9||robotrow<0||robotcol>9||robotcol<0){
            cout<<"invalid input\n";
            cout<<"select the starting row for the robot(0-9)";
            cin>>robotrow;
            cout<<"select the starting colum for the robot(0-9)";
            cin>>robotcol;
        }
    
    cout<<"select the destination row for the robot(0-9)";
    cin>>endrow;
    cout<<"select the destination colum for the robot(0-9)";
    cin>>endcol;
    
    while (endrow>9||endrow<0||endcol>9||endcol<0||(endrow==robotrow&&endcol==robotcol)){
            cout<<"invalid input\n";
            cout<<"select the destination row for the robot(0-9)";
            cin>>endrow;
            cout<<"select the destination colum for the robot(0-9)";
            cin>>endcol;
        }
    
    //promp thte suer fro number of obstacle
    cout<<"Number of obstacle(0-98)";
    cin>>obstacleCount;
    
    while (obstacleCount>98||obstacleCount<0){
            cout<<"invalid input\n";
            cout<<"select the number of obstacle between 0 to 98!!";
            cin>>obstacleCount;
        }
    
    //output the map using . to represent each grid
    
    for (int row=0;row<10;row++){
        for (int col=0;col<10;col++){
            grid[row][col]='.';
        }
    }
    
    //output the sign in the map created
    grid[robotrow][robotcol]='S';
    grid[endrow][endcol]='E';
    
    //ramdomly generate obstaclein the map
    for(int i=0;i<obstacleCount;i++)
    {
        obstacleRow = rand() % 10;
        obstacleCol = rand() % 10;
        
        while(grid[obstacleRow][obstacleCol] != '.')
        {
            obstacleRow = rand() % 10;
            obstacleCol = rand() % 10;
        }
        grid[obstacleRow][obstacleCol] = '#';
    }
    
    
    //Autopath finding
    bool found=false;
    
    bool visited[10][10];
    for (int row=0;row<10;row++){
        for (int col=0;col<10;col++){
            visited[row][col]=false;
        }
    }
    
    positions.push(make_pair(robotrow,robotcol));
    visited[robotrow][robotcol]=true;
    
    int currentrow;
    int currentcol;
    
    while(!positions.empty()&& !found){
        currentrow=positions.front().first;
        currentcol=positions.front().second;
        positions.pop();
        
        
            int pathrow;
            int pathcol;
        
        //up
            pathrow=currentrow-1;
            pathcol=currentcol;
            if (pathrow>=0&&pathrow<10&&
                pathcol>=0&&pathcol<10&&
                grid[pathrow][pathcol] != '#'&&
                visited[pathrow][pathcol]==false) {
                visited[pathrow][pathcol]=true;
                parent[pathrow][pathcol]={currentrow,currentcol};
                if (grid[pathrow][pathcol] == 'E') {
                    found=true;
                }
                else{
                    positions.push(make_pair(pathrow,pathcol));
                }
            }
        
        
        //down
            pathrow=currentrow+1;
            pathcol=currentcol;
            if (pathrow>=0&&pathrow<10&&
                pathcol>=0&&pathcol<10&&
                grid[pathrow][pathcol] != '#'&&
                visited[pathrow][pathcol]==false) {
                visited[pathrow][pathcol]=true;
                parent[pathrow][pathcol]={currentrow,currentcol};
                if (grid[pathrow][pathcol] == 'E') {
                    found=true;
                }
                else{
                    positions.push(make_pair(pathrow,pathcol));
                }
            }
        
        
        //left
            pathrow=currentrow;
            pathcol=currentcol-1;
            if (pathrow>=0&&pathrow<10&&
                pathcol>=0&&pathcol<10&&
                grid[pathrow][pathcol] != '#'&&
                visited[pathrow][pathcol]==false) {
                visited[pathrow][pathcol]=true;
                parent[pathrow][pathcol]={currentrow,currentcol};
                if (grid[pathrow][pathcol] == 'E') {
                    found=true;
                }
                else{
                    positions.push(make_pair(pathrow,pathcol));
                }
            }
        
        //right
            pathrow=currentrow;
            pathcol=currentcol+1;
            if (pathrow>=0&&pathrow<10&&
                pathcol>=0&&pathcol<10&&
                grid[pathrow][pathcol] != '#'&&
                visited[pathrow][pathcol]==false) {
                visited[pathrow][pathcol]=true;
                parent[pathrow][pathcol]={currentrow,currentcol};
                if (grid[pathrow][pathcol] == 'E') {
                    found=true;
                }
                else{
                    positions.push(make_pair(pathrow,pathcol));
                }
            }
    }
    
    
    current = make_pair(endrow, endcol);
    if(found){
        while(current!=make_pair(robotrow,robotcol)){

            if (grid[current.first][current.second]!='S'&&
                grid[current.first][current.second]!='E'&&
                grid[current.first][current.second]!='#')
            {
                grid[current.first][current.second]='*';
            }
            current=make_pair(parent[current.first][current.second].first,parent[current.first][current.second].second);
        }
    }
    
    
    if (found==true) {
        cout<<"Path found\n";
    }
    else if(!found){
        cout<<"NO path exist\n";
    }
    
    for (int row=0;row<10;row++){
        for (int col=0;col<10;col++){
            if (grid[row][col]=='*'){
                count++;
            }
        }
    }
    
    if(found){
        count++;
        cout<<"Total Step:"<<count<<"\n";
    }
    
    for (int row=0;row<10;row++){
        for (int col=0;col<10;col++){
            cout<<grid[row][col];
        }
        cout<<endl;
    }
    
    
    
    //input for what weach key do (testing beofre autopath finding
    /*while(robotrow!=endrow||robotcol!=endcol)
    {
        cout<<"Contorl robot's movement by W,A,S or D\n";
        cin>>move;
        nextrow=robotrow;
        nextcol=robotcol;
        
        if (move=='W')
        {
            nextrow=nextrow - 1;
        }
        else if (move=='A')
        {
            nextcol=nextcol-1;
        }
        else if(move=='S')
        {
            nextrow=nextrow+1;
        }
        else if (move=='D')
        {
            nextcol=nextcol+1;
        }
        else
        {
            cout<<"Only W,A,S or D can work!!!";
        }
        
        if (nextrow >= 0 && nextrow < 10 &&
            nextcol >= 0 && nextcol < 10 &&
            (grid[nextrow][nextcol] == '.'||grid[nextrow][nextcol] == 'E'))
        {
            grid[robotrow][robotcol]='.';
            robotrow=nextrow;
            robotcol=nextcol;
            grid[robotrow][robotcol]='S';
        }
        else{
            cout<<"Invalid move! It's block/out of boundary\n";
            grid[robotrow][robotcol]='S';
        }
        
        for (int row=0;row<10;row++){
            for (int col=0;col<10;col++){
                cout<<grid[row][col];
            }
            cout<<endl;
        }
    }
    
    cout<<"Congratulation!! You made it!";*/
    
    return 0;
    
    
}
