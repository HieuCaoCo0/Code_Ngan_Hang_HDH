#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;

typedef struct {
	char name[8];
	char ext[3];
	unsigned char attr;
	unsigned char reserved[10];
	unsigned short time;
	unsigned short date;
	unsigned short first_cluster;
	unsigned int size;
}ROOT;

// Khoi tao mot muc file de mo phong FAT16
void createFile(ROOT &file, const char *name,const char *ext, int cluster, int size) {
    memset(&file, 0, sizeof(ROOT));
    // Dien dau cach vao ten va extension
    memset(file.name, ' ', 8);
    memset(file.ext, ' ', 3);
    // Sao chep ten file
    strncpy(file.name, name, 8);
    strncpy(file.ext, ext, 3);
    file.attr = 0x20; // Archive
    file.first_cluster = cluster;
    file.size = size;
}

int main(){
	// Kiem tra kich thuoc cau truc
    cout << "Size of ROOT: " << sizeof(ROOT) << " bytes\n\n";
    // Tao du lieu thu muc goc FAT16 gia lap
    ROOT root[512];
    createFile(root[0], "HELLO", "TXT", 5, 1024);
    createFile(root[1], "WORLD", "DOC", 8, 2048);
    createFile(root[2], "TEST", "PDF", 12, 500);
    createFile(root[3], "DATA", "BIN", 20, 4096);
    // Danh dau ket thuc danh sach
    root[4].name[0] = 0x00;
    
    ROOT *entries = (ROOT*) root;
    //---- 1. In ten va kich thuoc cac file ----
    for (int i = 0; i <= 512; i++){
    	unsigned char first_byte = (unsigned char)entries[i].name[0];
    	if (first_byte == 0x00) break;
    	if (first_byte == 0xE5 || first_byte == ' ') continue;
    	if (entries[i].attr & 0x08 || entries[i].attr & 0x10) continue;
    	// In ten file
    	for (int j = 0; j < 8 && entries[i].name[j] != ' '; j++){
    		cout << entries[i].name[j];
		}
		// In ext
		if (entries[i].ext[0] != ' '){
			cout << ".";
			for (int j = 0; j < 3 && entries[i].ext[j] != ' '; j++){
				cout << entries[i].ext[j];
			}
		}
		cout << "\t" << entries[i].size << "\n";
    }
    // ---- 2.Tim file va first_cluster -----
    char file_name[9];
    char str[9];
    int first_cluster = -1;
    
    scanf("%8s", file_name);
    // Chuyen thanh full caps
    for (int i = 0; i < file_name[i] != '\0';i++){
    	if (file_name[i] >= 'a' && file_name[i] <= 'z'){
    		file_name[i] -= 32;
		}
	}
//	printf("%8s\n", file_name);
    for (int i = 0; i < 512; i++){
    	unsigned char first_byte =(unsigned char)entries[i].name[0];
    	if (first_byte == 0x00) break;
    	if (first_byte == 0xE5 || first_byte == ' ') continue;
    	if (entries[i].attr & 0x08 || entries[i].attr & 0x10) continue;
    	// Sao chep ten file vao str
    	int k;
    	for (k = 0; k < 8 && entries[i].name[k] != ' '; k++){
    		str[k] = entries[i].name[k];
		}
		str[k] = '\0';
//		printf("%8s\n", str);
		// So sanh ten file
		if (strcmp(file_name, str) == 0){
			first_cluster = entries[i].first_cluster;
			break;
		}
	}
	if (first_cluster != -1){
		cout << first_cluster << "\n";
	} else cout << "Khong tim thay\n";
	
	return 0;
    
    
}