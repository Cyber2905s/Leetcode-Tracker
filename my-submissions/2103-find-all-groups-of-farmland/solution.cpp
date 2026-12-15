class Solution {
    void dfs(vector<vector<int>>& land, vector<vector<int>>& ans, vector<vector<int>>& vis,int i,int j,int& sx, int& sy, int& lx, int& ly,int n, int m){
        vis[i][j] = 1;
        queue<pair<int,int>> q;
        q.push({i,j});
        while(!q.empty()){
            int x = q.front().first;
            int y = q.front().second;
            q.pop();
            if(x<sx) sx = x;
            if(x>lx) lx = x;
            if(y<sy) sy = y;
            if(y>ly) ly = y;
            int dr[] = {-1,0,1,0};
            int dc[] = {0,1,0,-1};
            for(int i=0;i<4;i++){
                int nr = dr[i]+x;
                int nc = dc[i]+y;
                if(nr>=0 && nr<n && nc>=0 && nc<m && land[nr][nc]==1 && !vis[nr][nc]){
                    vis[nr][nc] = 1;
                    q.push({nr,nc});
                }
            }
        }
    }
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
      vector<vector<int>> ans;
      int n = land.size();
      int m = land[0].size();
      vector<vector<int>> vis(n,vector<int>(m,0));
      for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(land[i][j]==1 && !vis[i][j]){
                int sx=i,sy=j,lx=i,ly=j;
                dfs(land,ans,vis,i,j,sx,sy,lx,ly,n,m);
                ans.push_back({sx,sy,lx,ly});
            }
        }
      }
      return ans;
    }
};
