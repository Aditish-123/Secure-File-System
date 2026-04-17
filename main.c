#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h> 

#define SECRET_KEY 1234 

// -------- POPUP HELPER --------
void showPopup(char *title, char *msg, UINT type) {
    MessageBox(NULL, msg, title, type | MB_TOPMOST);
}

// -------- LOGIN --------
int login() {
    char user[20], pass[20], fileUser[20], filePass[20];
    FILE *fp = fopen("users.txt", "r");
    if(!fp) {
        showPopup("Error", "users.txt not found!", MB_ICONERROR);
        return 0;
    }
    printf("Enter Username: "); scanf("%s", user);
    printf("Enter Password: "); scanf("%s", pass);
    fscanf(fp, "%s %s", fileUser, filePass);
    fclose(fp);
    if(strcmp(user, fileUser) == 0 && strcmp(pass, filePass) == 0) {
        int otp = rand() % 9000 + 1000;
        int entered;
        char otpStr[50];
        sprintf(otpStr, "Your OTP: %d", otp);
        showPopup("OTP", otpStr, MB_ICONINFORMATION);
        printf("Enter OTP: "); scanf("%d", &entered);
        return (otp == entered);
    }
    return 0;
}

// -------- LOGS --------
void logData(char action[], char file[]) {
    FILE *log = fopen("log.txt", "a");
    if(!log) return;
    time_t t; time(&t);
    fprintf(log, "[%s] %s: %s", action, file, ctime(&t));
    fclose(log);
}

// -------- FILE PROCESSING --------
void processFile(char file[], int key) {
    FILE *in = fopen(file, "rb"); 
    if(!in) {
        showPopup("File Error", "File not found!", MB_ICONERROR);
        return;
    }
    FILE *out = fopen("temp.tmp", "wb");
    int ch;
    while((ch = fgetc(in)) != EOF) fputc(ch ^ key, out);
    fclose(in); fclose(out);
    remove(file); rename("temp.tmp", file);
}

// -------- MAIN --------
int main() {
    srand(time(0));
    if(!login()) return 0;

    int choice, inputKey;
    char file[100];

    while(1) {
        system("cls"); 
        printf("\n==== SECURE FILE SYSTEM ====\n");
        printf("1. Encrypt File\n");
        printf("2. Decrypt File\n");
        printf("3. View Logs\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        
        if(scanf("%d", &choice) != 1) {
            while(getchar() != '\n'); 
            continue;
        }

        if(choice == 4) break;

        switch(choice) {
            case 1:
            case 2:
                printf("Enter filename: "); scanf("%s", file);
                printf("Enter key: "); scanf("%d", &inputKey);
                
                if(inputKey == SECRET_KEY) {
                    processFile(file, SECRET_KEY);
                    logData(choice == 1 ? "Encrypted" : "Decrypted", file);
                    showPopup("Success", "Successfully Done!", MB_ICONINFORMATION);
                } else {
                    showPopup("Error", "Wrong Key!", MB_ICONERROR);
                }
                break;

            case 3:
                system("cls");
                printf("--- LOGS ---\n\n");
                FILE *l = fopen("log.txt", "r");
                if(l) { 
                    char c; 
                    while((c=fgetc(l))!=EOF) printf("%c", c); 
                    fclose(l); 
                }
                printf("\n\nPress Enter to return...");
                getchar(); getchar(); 
                break;

            default:
                showPopup("Error", "Invalid Choice!", MB_ICONWARNING);
        }
    }
    return 0;
}