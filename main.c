#include <stdio.h>
#include <stdlib.h>

// ================= GREEDY =================
struct Item {
    int id, value, weight;
    float ratio;
};

void sortItems(struct Item items[], int n) {
    for(int i=0;i<n-1;i++) {
        for(int j=i+1;j<n;j++) {
            if(items[i].ratio < items[j].ratio) {
                struct Item temp = items[i];
                items[i] = items[j];
                items[j] = temp;
            }
        }
    }
}

void optimizeTruck(int capacity, int n) {
    struct Item items[n];

    printf("\nEnter package details (value weight):\n");
    for(int i=0;i<n;i++) {
        scanf("%d %d",&items[i].value,&items[i].weight);
        items[i].id = i+1;
        items[i].ratio = (float)items[i].value/items[i].weight;
    }

    sortItems(items,n);

    float totalProfit = 0;

    printf("\nSelected packages:\n");
    for(int i=0;i<n;i++) {
        if(capacity >= items[i].weight) {
            printf("Package %d FULL\n", items[i].id);
            totalProfit += items[i].value;
            capacity -= items[i].weight;
        } else {
            printf("Package %d PARTIAL\n", items[i].id);
            totalProfit += items[i].ratio * capacity;
            break;
        }
    }

    printf("Total Profit: %.2f\n", totalProfit);
}


// ================= DP =================
int max(int a,int b){
    return (a>b)?a:b;
}

void selectPackages(int capacity, int n) {
    int val[n], wt[n];

    printf("\nEnter package details (value weight):\n");
    for(int i=0;i<n;i++) {
        scanf("%d %d",&val[i],&wt[i]);
    }

    int dp[n+1][capacity+1];

    for(int i=0;i<=n;i++) {
        for(int w=0;w<=capacity;w++) {
            if(i==0 || w==0)
                dp[i][w]=0;
            else if(wt[i-1]<=w)
                dp[i][w]=max(val[i-1]+dp[i-1][w-wt[i-1]], dp[i-1][w]);
            else
                dp[i][w]=dp[i-1][w];
        }
    }

    printf("Maximum Profit (DP): %d\n", dp[n][capacity]);
}


// ================= BACKTRACKING =================
int board[20], solutionCount;

int isSafe(int row,int col){
    for(int i=1;i<row;i++){
        if(board[i]==col || abs(board[i]-col)==abs(i-row))
            return 0;
    }
    return 1;
}

void solveRoutes(int row,int n){
    for(int col=1;col<=n;col++){
        if(isSafe(row,col)){
            board[row]=col;
            if(row==n){
                solutionCount++;
                printf("\nRoute %d:\n",solutionCount);
                for(int i=1;i<=n;i++){
                    for(int j=1;j<=n;j++){
                        if(board[i]==j) printf("D ");
                        else printf(". ");
                    }
                    printf("\n");
                }
            } else {
                solveRoutes(row+1,n);
            }
        }
    }
}


// ================= MAIN =================
int main() {
    int choice, n, capacity;
    int running = 1;

    while(running){
        printf("\n===== Smart Delivery System =====\n");
        printf("1. Greedy (Truck Load)\n");
        printf("2. Dynamic Programming (Package Selection)\n");
        printf("3. Backtracking (Route Planning)\n");
        printf("4. Exit\n");
        printf("Enter choice: ");

        if(scanf("%d",&choice) != 1){
            printf("Invalid input!\n");
            while(getchar()!='\n'); // clear buffer
            continue;
        }

        switch(choice){

            case 1:
                printf("Enter number of packages: ");
                scanf("%d",&n);
                printf("Enter truck capacity: ");
                scanf("%d",&capacity);
                optimizeTruck(capacity,n);
                break;

            case 2:
                printf("Enter number of packages: ");
                scanf("%d",&n);
                printf("Enter truck capacity: ");
                scanf("%d",&capacity);
                selectPackages(capacity,n);
                break;

            case 3:
                printf("Enter number of delivery zones: ");
                scanf("%d",&n);
                solutionCount = 0;
                solveRoutes(1,n);
                break;

            case 4:
                printf("Exiting program...\n");
                running = 0;
                break;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}