#include <iostream>
using namespace std;
int main(){
	// Mo phong bang FAT16
	const int N = 10;
	
	// 0: cluster trống
    // 0xFFF8: kết thúc chuỗi cluster
    int fat[N] = {
        0xFFF8, // Cluster 0
        0,      // Cluster 1: trống
        5,      // Cluster 2: cluster tiếp theo là 5
        0,      // Cluster 3: trống
        0,      // Cluster 4: trống
        7,      // Cluster 5: cluster tiếp theo là 7
        0,      // Cluster 6: trống
        0xFFF8, // Cluster 7: kết thúc chuỗi
        0,      // Cluster 8: trống
        0       // Cluster 9: trống
    };
    
	//1. Liet ke cluster trong N cluster dau tien
	for (int i = 0; i < N; i++){
		if (fat[i] == 0) cout << i << " ";
	}
	//2. Liet ke cac cluster cua file bat dau tu cluster thu n = 2
	int cur = 2;
	while (cur < 0xFFF8){
		cout << "->" << cur << " ";
		cur = fat[cur];
	}
	return 0;
}