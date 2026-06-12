#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#define N 100
#define PORT 8800
#define BUF_SIZE 512
#define total_rooms 12
#define size 256
typedef struct Rooms{
float value;
int num_beds;
char *date;
char *season;
int id;
}rooms_;


typedef struct Hotel{
char *name;
char *location;
char *description;
int totals_bookings;
rooms_ *room;//pinakas dwmatiwn

}hotel_;



typedef struct Book{
hotel_ *booking;//pinakas krathsewvn
hotel_ *avail;//pinakas diathesimwn krathsewn
hotel_ *hotels;//pinakas olwn twn dwmatiwn
rooms_ *room;
int total_hotels;
int total_bookings;
int total_avails;

}book_;
void hotel_list(book_ *Book);
void read_file(book_ *Book);
void view_list();
void read_file(book_ *Book);
void allocate_memory(book_ *Book);
void free_memory(book_ *Book);

//void hotel_list(book_ *Book);
void read_file_hotels(book_ *Book);
//void* handle_client(void* arg);
void search_by(book_ *Book,char location[BUF_SIZE],int beds,char price[BUF_SIZE]);
//void free_memory(book_ *Book);
//void allocate_memory(book_ *Book);
void trim_newline(char *str);
void triming(book_ *Book);
void read_file_avails(book_ *Book);
void read_file_bookings(book_ *Book);
void read_file_bookings_case(book_ *Book);
void write_file_bookings_append(book_ *Book,int id);
void write_file_bookings(book_ *Book);
//void read_file_bookings_num(book_ *Book,int id);
void write_file_avails(book_ *Book);
void avail_list(book_ *Book);
void search_book_id(int id,book_ *Book);


int main() {
char location[BUF_SIZE];
char price[BUF_SIZE];
int beds;
int sock;
int i;
int id;
book_ Book;
rooms_ Rooms;
char buffer[BUF_SIZE];
int booked;
allocate_memory(&Book);

read_file_hotels(&Book);
//hotel_list(&Book);

struct sockaddr_in server_addr;
char message[BUF_SIZE], response[BUF_SIZE];
int bytes;
int option;

sock = socket(AF_INET, SOCK_STREAM, 0);
if (sock < 0) {
perror("socket failed");
exit(EXIT_FAILURE);
}

server_addr.sin_family = AF_INET;
server_addr.sin_port = htons(PORT);
if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
perror("inet_pton failed");
exit(EXIT_FAILURE);
}

if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
perror("connect failed");
close(sock);
exit(EXIT_FAILURE);
}
printf("Connected to server on port %d.\n", PORT);




while(option!=4){
view_list();

printf("Choose an option:");
scanf("%d",&option);
//avail_list(&Book);
while ((getchar()) != '\n');
switch(option){
case 1:send(sock, &option, sizeof(option), 0);
while(strcasecmp(location,"athens")!=0 && strcasecmp(location,"volos")!=0 && strcasecmp(location,"lamia")!=0)
{
printf("Choose location (type:'Athens' ,'Lamia' ,'Volos'): ");
fgets(location,sizeof(location),stdin);
location[strcspn(location, "\n")] = '\0';

}
send(sock,location,strlen(location),0);
sleep(1);

while(strcasecmp(price,"high")!=0 && strcasecmp(price,"low")!=0)
{
printf("\nChoose a season (type 'high' or 'low' ):");
fgets(price,sizeof(price),stdin);
price[strcspn(price,"\n")]='\0';
}
send(sock,price,strlen(price),0);
sleep(1);
while(beds!=1 && beds!=2)
{
printf("\nchoose number of beds (type: '1' or '2' ):");
scanf("%d",&beds);
while ((getchar()) != '\n');
}
send(sock,&beds,sizeof(beds),0);
sleep(1);

read_file_avails(&Book);
//avail_list(&Book);
search_by(&Book,location,beds,price);
location[0]='\0';
price[0]='\0';
beds=0;
break;

case 2:send(sock, &option, sizeof(option), 0);
read_file_avails(&Book);
printf("\nType the room's ID:");
scanf("%d",&id);
send(sock,&id,sizeof(id),0);
recv(sock,&booked,sizeof(booked),0);
if(booked==1){
printf("You have succesfully booked the room with ID:%d",id);
}
else{
printf("The room with ID:%d is not available",id);
}

break;

case 3: send(sock, &option, sizeof(option), 0);
printf("\nType the room's ID you have booked:");
scanf("%d",&id);
send(sock,&id,sizeof(id),0);
read_file_bookings(&Book);
search_book_id(id,&Book);

 


break;

case 4:close(sock);
break;
default:printf("invalid choice\n\n");
break;
}
}

//view_list(&Book);
free_memory(&Book);
return 0;
}




void view_list(){
printf("\n\nMenu selections:\n");
printf("-----------------------------------------------------------\n");
printf("1.Search Room.\n");
printf("2.Book a Room.\n");
printf("3.View your Bookings.\n");
printf("4.Exit.\n");

}





void read_file(book_ *Book){
int i;
FILE *temp,*temp2;
temp=fopen("Hotels.txt","r");
for(i=0;i<12;i++){
fgets(Book->hotels[i].name,256,temp);
fgets(Book->hotels[i].location,256,temp);
fgets(Book->hotels[i].description,256,temp);
//fgets(Book.hotels[i].room[0].num_beds,256,temp);
//fgets(Book.hotels[i].room[0].value,256,temp);
//fscanf(temp,"%s\n",Book.hotels[i].name);
//fscanf(temp,"%s\n",Book.hotels[i].location);
//fscanf(temp,"%s\n",Book.hotels[i].description);
fscanf(temp,"%d\n",&Book->hotels[i].room[0].num_beds);
fscanf(temp,"%f\n",&Book->hotels[i].room[0].value);
//fscanf(temp,"%s\n",Book.hotels[i].room[0].season);
//fscanf(temp,"%s\n",Book.hotels[i].room[0].date);
fgets(Book->hotels[i].room[0].season,256,temp);
fgets(Book->hotels[i].room[0].date,256,temp);
fscanf(temp,"\n");
}
}

void hotel_list(book_ *Book){
int i;
for(i=0;i<12;i++){
printf("Hotel name: %s \t",Book->hotels[i].name);
printf("location: %s \t",Book->hotels[i].location);
printf("description: %s \t",Book->hotels[i].description);
printf("number of beds: %d \t",Book->hotels[i].room[0].num_beds);
printf("value: %f \t",Book->hotels[i].room[0].value);
printf("season: %s \t",Book->hotels[i].room[0].season);
printf("season:%s \t",Book->hotels[i].room[0].date);
printf("\n\n");
}

}


void allocate_memory(book_ *Book) {
Book->booking = malloc(N * sizeof(hotel_));
Book->hotels = malloc(N * sizeof(hotel_));
Book->avail =malloc(N * sizeof(hotel_));

for (int i = 0; i < N; i++) {
Book->booking[i].description = malloc(size * sizeof(char));
Book->booking[i].location = malloc(size * sizeof(char));
Book->booking[i].name = malloc(size * sizeof(char));
Book->booking[i].room = malloc(N * sizeof(rooms_));

Book->avail[i].description = malloc(size * sizeof(char));
Book->avail[i].location = malloc(size * sizeof(char));
Book->avail[i].name = malloc(size * sizeof(char));
Book->avail[i].room = malloc(N * sizeof(rooms_));

Book->hotels[i].description = malloc(size * sizeof(char));
Book->hotels[i].location = malloc(size * sizeof(char));
Book->hotels[i].name = malloc(size * sizeof(char));
Book->hotels[i].room = malloc(N * sizeof(rooms_));
}

for (int i = 0; i < N; i++) {
Book->booking[i].room[0].season = malloc(size * sizeof(char));
Book->booking[i].room[0].date = malloc(size * sizeof(char));

Book->hotels[i].room[0].season = malloc(size * sizeof(char));
Book->hotels[i].room[0].date = malloc(size * sizeof(char));

Book->avail[i].room[0].season = malloc(size * sizeof(char));
Book->avail[i].room[0].date = malloc(size * sizeof(char));

}
}
void free_memory(book_ *Book) {
for (int i = 0; i < N; i++) {
free(Book->booking[i].room[0].season);
free(Book->booking[i].room[0].date);
free(Book->hotels[i].room[0].season);
free(Book->hotels[i].room[0].date);
free(Book->avail[i].room[0].season);
free(Book->avail[i].room[0].date);
}

for (int i = 0; i < N; i++){
free(Book->booking[i].description);
free(Book->booking[i].location);
free(Book->booking[i].name);
free(Book->booking[i].room);

free(Book->avail[i].description);
free(Book->avail[i].location);
free(Book->avail[i].name);
free(Book->avail[i].room);

free(Book->hotels[i].description);
free(Book->hotels[i].location);
free(Book->hotels[i].name);
free(Book->hotels[i].room);
}
free(Book->booking);
free(Book->hotels);
free(Book->avail);
}


void search_book_id(int id,book_ *Book){
int i;
int flag;
for(i=0;i<Book->total_bookings;i++){
if(Book->booking[i].room[0].id==id){
flag=1;
break;
}
else{
flag=0;
}
}

if(flag==1){
printf("Hotel name: %s \t",Book->booking[i].name);
printf("location: %s \t",Book->booking[i].location);
printf("description: %s \t",Book->booking[i].description);
printf("number of beds: %d \t",Book->booking[i].room[0].num_beds);
printf("value: %f \t",Book->booking[i].room[0].value);
printf("season: %s \t",Book->booking[i].room[0].season);
printf("Date:%s \t",Book->booking[i].room[0].date);
printf("Room's ID:%d \t",Book->booking[i].room[0].id);
printf("\n\n");
}


else{
printf("\nDid not find the room with ID: %d",id);

}

}


void read_file_bookings(book_ *Book){

int i;
FILE *temp;
int num;
temp = fopen("Bookings_num.txt", "r");
if(temp!=NULL){
fscanf(temp,"%d\n",&Book->total_bookings);
//printf("o arithmos einai %d:",Book->total_bookings);
//Book->total_bookings++;
fclose(temp);
temp = fopen("Bookings.txt", "r");
for (i = 0; i < Book->total_bookings; i++) {
fgets(Book->booking[i].name, 256, temp);
trim_newline(Book->booking[i].name);

fgets(Book->booking[i].location, 256, temp);
trim_newline(Book->booking[i].location);

fgets(Book->booking[i].description, 256, temp);
trim_newline(Book->booking[i].description);

fscanf(temp, "%d\n", &Book->booking[i].room[0].num_beds);
fscanf(temp, "%f\n", &Book->booking[i].room[0].value);

fgets(Book->booking[i].room[0].season, 256, temp);
trim_newline(Book->booking[i].room[0].season);

fgets(Book->booking[i].room[0].date, 256, temp);
trim_newline(Book->booking[i].room[0].date);
fscanf(temp,"%d\n",&Book->booking[i].room[0].id);
//fscanf(temp, "\n"); 
}
}

else{
Book->total_bookings=0;
}

fclose(temp);
}


void trim_newline(char *str) {

size_t len = strlen(str);
while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r' || str[len - 1] == '$')) {
str[len - 1] = '\0';
len--;
}
}


void search_by(book_ *Book,char location[BUF_SIZE],int beds,char price[BUF_SIZE]){
int i;
int j;
int flag;

for(i=0;i<Book->total_avails;i++){
if (strcasecmp(Book->avail[i].location,location)==0 && strcasecmp(Book->avail[i].room[0].season,price)==0 && Book->avail[i].room[0].num_beds==beds){

flag=1;
break;
}


else{
flag=0;
}
}
//printf("%d",flag);
if(flag==1){
printf("\n\nThis room is available for booking\n\n");
printf("Hotel name: %s \t",Book->avail[i].name);
printf("location: %s \t",Book->avail[i].location);
printf("description: %s \t",Book->avail[i].description);
printf("number of beds: %d \t",Book->avail[i].room[0].num_beds);
printf("value: %f \t",Book->avail[i].room[0].value);
printf("season: %s \t",Book->avail[i].room[0].season);
printf("Date:%s \t",Book->avail[i].room[0].date);
printf("Room's ID:%d \t",Book->avail[i].room[0].id);
printf("\n");
printf("\nYou can book the room by using room's ID\n\n");
}
else{
printf("\nThis room is not available\n\n");
}
}

void read_file_avails(book_ *Book){

int i;
FILE *temp;

temp = fopen("Available.txt", "r");
if (!temp) {
perror("Could not open Hotels.txt");
exit(EXIT_FAILURE);
}

fscanf(temp,"%d\n",&Book->total_avails);
for (i = 0; i <Book->total_avails ; i++) {


fgets(Book->avail[i].name, 256, temp);
trim_newline(Book->avail[i].name);

fgets(Book->avail[i].location, 256, temp);
trim_newline(Book->avail[i].location);

fgets(Book->avail[i].description, 256, temp);
trim_newline(Book->avail[i].description);

fscanf(temp, "%d\n", &Book->avail[i].room[0].num_beds);
fscanf(temp, "%f\n", &Book->avail[i].room[0].value);

fgets(Book->avail[i].room[0].season, 256, temp);
trim_newline(Book->avail[i].room[0].season);

fgets(Book->avail[i].room[0].date, 256, temp);
trim_newline(Book->avail[i].room[0].date);
fscanf(temp,"%d\n",&Book->avail[i].room[0].id);
fscanf(temp, "\n"); 
}

fclose(temp);
}



void avail_list(book_ *Book){
int i;

for(i=0;i < Book->total_avails; i++){
printf("Hotel name: %s \t",Book->avail[i].name);
printf("location: %s \t",Book->avail[i].location);
printf("description: %s \t",Book->avail[i].description);
printf("number of beds: %d \t",Book->avail[i].room[0].num_beds);
printf("value: %f \t",Book->avail[i].room[0].value);
printf("season: %s \t",Book->avail[i].room[0].season);
printf("season:%s \t",Book->avail[i].room[0].date);
printf("Room ID:%d\t",Book->avail[i].room[0].id);
printf("\n\n");
}

}

void read_file_hotels(book_ *Book) {
int i;
FILE *temp;
temp = fopen("Hotels.txt", "r");

if (!temp) {
perror("Could not open Hotels.txt");
exit(EXIT_FAILURE);
}
fscanf(temp,"%d\n",&Book->total_hotels);
for (i = 0; i < Book->total_hotels; i++) {
fgets(Book->hotels[i].name, 256, temp);
trim_newline(Book->hotels[i].name);

fgets(Book->hotels[i].location, 256, temp);
trim_newline(Book->hotels[i].location);

fgets(Book->hotels[i].description, 256, temp);
trim_newline(Book->hotels[i].description);

fscanf(temp, "%d\n", &Book->hotels[i].room[0].num_beds);
fscanf(temp, "%f\n", &Book->hotels[i].room[0].value);

fgets(Book->hotels[i].room[0].season, 256, temp);
trim_newline(Book->hotels[i].room[0].season);

fgets(Book->hotels[i].room[0].date, 256, temp);
trim_newline(Book->hotels[i].room[0].date);
fscanf(temp,"%d\n",&Book->hotels[i].room[0].id);

fscanf(temp, "\n"); 
}

fclose(temp);
}
