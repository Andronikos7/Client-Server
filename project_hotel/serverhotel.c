#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<pthread.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<fcntl.h>
#include<semaphore.h>
#define N 100
#define PORT 8800
#define BUF_SIZE 512
#define size 256
typedef struct Rooms{
float value;
int num_beds;
//int id;
char *date;
char *season;
int id;
}rooms_;


typedef struct Hotel{
char *name;
char *location;
char *description;

rooms_ *room;//pinakas dwmatiwn

}hotel_;



typedef struct Book{
hotel_ *booking;//pinakas krathsewvn
hotel_ *avail;//pinakas diathesimwn dwmatiwn
hotel_ *hotels;//pinakas olwn twn dwmatiwn
rooms_ *room;
int total_hotels;
int total_bookings;
int total_avails;
}book_;

typedef struct {
int client_fd;
book_ *Book;
} client_data;

void hotel_list(book_ *Book);
void read_file_hotels(book_ *Book);
void* handle_client(void* arg);
void search_by(book_ *Book,char location[BUF_SIZE],int beds,char price[BUF_SIZE]);
void free_memory(book_ *Book);
void allocate_memory(book_ *Book);
void trim_newline(char *str);
void triming(book_ *Book);
void read_file_avails(book_ *Book);
void read_file_bookings(book_ *Book);
void read_file_bookings_case(book_ *Book);//den diavazei total_bookings
int write_file_bookings_append(book_ *Book,int id);
void write_file_bookings(book_ *Book);
//void read_file_bookings_num(book_ *Book,int id);
void write_file_avails(book_ *Book);
void avail_list(book_ *Book);
void search_book_id(int id,book_ *Book);

sem_t sem_book;
int main(){

char buffer[BUF_SIZE];
char location[BUF_SIZE];
char beds[BUF_SIZE];
char price[BUF_SIZE];
int id;
//hotel_ Hotel;
book_ Book;
//rooms_ Room;
int i,server_fd,client_fd;
struct sockaddr_in server_addr, client_addr;
socklen_t client_len = sizeof(client_addr);
//Book.room=malloc(N*sizeof(rooms_));
sem_init(&sem_book,0,1);
allocate_memory(&Book);




read_file_hotels(&Book);
read_file_bookings(&Book);
write_file_avails(&Book);
read_file_avails(&Book);

 

//hotel_list(&Book);
avail_list(&Book);

server_fd = socket(AF_INET, SOCK_STREAM, 0); // create TCP socket
if (server_fd < 0) {
perror("socket failed");
exit(EXIT_FAILURE);
}
printf("[+] Socket created successfully\n");




server_addr.sin_family = AF_INET;
server_addr.sin_port = htons(PORT);
server_addr.sin_addr.s_addr = INADDR_ANY;


printf("syndesh socket");
if(bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr))<0) 
{
perror("bind failed");
close(server_fd);
exit(EXIT_FAILURE);
}
if (listen(server_fd, 5) < 0) {
perror("listen failed");
close(server_fd);
exit(EXIT_FAILURE);
}
printf("o server akoyei on port %d\n",PORT);




while(1){

client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
if (client_fd < 0) {
perror("accept failed");
continue;
}

client_data *data = malloc(sizeof(client_data));
data->client_fd = client_fd;
data->Book = &Book;

pthread_t tid;
if (pthread_create(&tid, NULL, handle_client, data) != 0) {
perror("pthread_create failed");
close(client_fd);
free(data);
} else {
pthread_detach(tid);
}




}
close(server_fd);

//return 0;


//hotel_list(Book);



sem_destroy(&sem_book);
free_memory(&Book);


return 0;

}

void* handle_client(void* arg) {
client_data *data = (client_data*)arg;
int client_fd = data->client_fd;
book_ *Book = data->Book;
free(data);
int bytes;
int option = 0;
char buffer[BUF_SIZE];
char location[BUF_SIZE];
int beds;
char price[BUF_SIZE];
int id;
int booked;

while (option != 4) {
bytes = recv(client_fd, &option, sizeof(option), 0);
if (bytes <= 0) {
perror("recv failed");
break;
}

printf("Received option: %d\n", option);

switch (option) {
case 1:
bytes = recv(client_fd, location, sizeof(location), 0);
if (bytes > 0) {
location[bytes] = '\0';
location[strcspn(location, "\n")] = '\0'; // remove newline if any
// printf("%s",location);
// fflush(stdout);

}
bytes = recv(client_fd, price , sizeof(price), 0);
if (bytes > 0) {
price[bytes] = '\0';
price[strcspn(price, "\n")] = '\0'; // remove newline if any
//printf("%s",price);

}
bytes = recv(client_fd,&beds, sizeof(beds), 0);
if (bytes > 0) {

printf("%s\n%s\n%d\n",location,price,beds);
fflush(stdout);

}
search_by(Book,location,beds,price);
option=0;
break;

case 2:
sem_wait(&sem_book);
//printf("ok");
bytes=recv(client_fd,&id,sizeof(id),0);

booked=write_file_bookings_append(Book, id);
read_file_bookings(Book);
write_file_bookings(Book);
read_file_bookings(Book);
write_file_avails(Book);
read_file_avails(Book);
send(client_fd,&booked,sizeof(booked),0);
int i;
/*for(i=0;i<2;i++){
printf("IDi:%d\n",Book->booking[i].room[0].id);} */
option=0;

sem_post(&sem_book);
break;

case 3:

bytes=recv(client_fd,&id,sizeof(id),0);
read_file_bookings(Book);
search_book_id(id,Book);
break;

case 4:
close(client_fd);
pthread_exit(NULL);
break;

default:
printf("invalid choice\n\n");
break;
}
}

close(client_fd);
return NULL;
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


void avail_list(book_ *Book){
int i;
for(i=0;i<Book->total_hotels;i++){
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





void hotel_list(book_ *Book){
int i;
for(i=0;i<Book->total_hotels;i++){
printf("Hotel name: %s \t",Book->hotels[i].name);
printf("location: %s \t",Book->hotels[i].location);
printf("description: %s \t",Book->hotels[i].description);
printf("number of beds: %d \t",Book->hotels[i].room[0].num_beds);
printf("value: %f \t",Book->hotels[i].room[0].value);
printf("season: %s \t",Book->hotels[i].room[0].season);
printf("season:%s \t",Book->hotels[i].room[0].date);
printf("Room ID:%d\t",Book->hotels[i].room[0].id);
printf("\n\n");
}

}


void search_by(book_ *Book,char location[BUF_SIZE],int beds,char price[BUF_SIZE]){
int i;
int j;


for(i=0;i<Book->total_avails;i++){
if (strcasecmp(Book->avail[i].location,location)==0 && strcasecmp(Book->avail[i].room[0].season,price)==0 && Book->avail[i].room[0].num_beds==beds){

printf("Hotel name: %s \t",Book->avail[i].name);
printf("location: %s \t",Book->avail[i].location);
printf("description: %s \t",Book->avail[i].description);
printf("number of beds: %d \t",Book->avail[i].room[0].num_beds);
printf("value: %f \t",Book->avail[i].room[0].value);
printf("season: %s \t",Book->avail[i].room[0].season);
printf("Date:%s \t",Book->avail[i].room[0].date);
printf("Room's ID:%d \t",Book->avail[i].room[0].id);
printf("\n\n");
}

}
}


void allocate_memory(book_ *Book) {
Book->booking = malloc(N * sizeof(hotel_));
Book->hotels = malloc(N * sizeof(hotel_));
Book->avail=malloc(N*sizeof(hotel_));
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

Book->avail[i].description = malloc(size * sizeof(char));
Book->avail[i].location = malloc(size * sizeof(char));
Book->avail[i].name = malloc(size * sizeof(char));
Book->avail[i].room = malloc(N * sizeof(rooms_));
}

for (int i = 0; i < N; i++) {
Book->booking[i].room[0].season = malloc(size * sizeof(char));
Book->booking[i].room[0].date = malloc(size * sizeof(char));
// Book->booking[i].room[0].num_beds=malloc(size* sizeof(int));

Book->hotels[i].room[0].season = malloc(size * sizeof(char));
Book->hotels[i].room[0].date = malloc(size * sizeof(char));
//Book->hotels[i].room[0].num_beds=malloc(size* sizeof(int));


Book->avail[i].room[0].season = malloc(size * sizeof(char));
Book->avail[i].room[0].date = malloc(size * sizeof(char));
//Book->avail[i].room[0].num_beds=malloc(size* sizeof(int));
}
}


void free_memory(book_ *Book) {
for (int i = 0; i < N; i++) {
free(Book->booking[i].room[0].season);
free(Book->booking[i].room[0].date);
free(Book->avail[i].room[0].season);
free(Book->avail[i].room[0].date);
free(Book->hotels[i].room[0].season);
free(Book->hotels[i].room[0].date);
}
for (int i = 0; i < N; i++) {
//free(Book->booking[i].room[0].num_beds);
free(Book->booking[i].description);
free(Book->booking[i].location);
free(Book->booking[i].name);
free(Book->booking[i].room);


// free(Book->avail[i].room[0].num_beds);bytes=recv(client_fd,&id,sizeof(id),0);
free(Book->avail[i].description);
free(Book->avail[i].location);
free(Book->avail[i].name);
free(Book->avail[i].room);


// free(Book->hotels[i].room[0].num_beds);
free(Book->hotels[i].description);
free(Book->hotels[i].location);
free(Book->hotels[i].name);
free(Book->hotels[i].room);

}

free(Book->booking);
free(Book->hotels);
free(Book->avail);
}


void trim_newline(char *str) {

size_t len = strlen(str);
while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r' || str[len - 1] == '$')) {
str[len - 1] = '\0';
len--;
}
}


void trim_buffer(char *str) {
if (str == NULL) return;

size_t len = strlen(str);
if (len == 0) return;

while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r' || str[len - 1] == ' ' || str[len - 1] == '$')) {
str[len - 1] = '\0';
len--;
}

}
void triming(book_ *Book){
int i;
for(i=0;i<12;i++){

trim_newline(Book->hotels[i].name);
trim_newline(Book->hotels[i].location);
trim_newline(Book->hotels[i].description);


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
fscanf(temp, "\n"); // μάλλον άχρηστο αυτό, μπορείς να το αφαιρέσεις
}

fclose(temp);
}


void read_file_bookings(book_ *Book){

int i;
FILE *temp;
int num;
temp = fopen("Bookings_num.txt", "r");
if(temp!=NULL){
fscanf(temp,"%d\n",&Book->total_bookings);
printf("o arithmos einai %d:",Book->total_bookings);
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
//fscanf(temp, "\n"); // μάλλον άχρηστο αυτό, μπορείς να το αφαιρέσεις
}
}

else{
Book->total_bookings=0;
}

fclose(temp);
}



int write_file_bookings_append(book_ *Book,int id){

FILE *temp;
int i;
for(i=0;i<Book->total_avails;i++){
if(Book->avail[i].room[0].id==id){

temp=fopen("Bookings_num.txt","w");
Book->total_bookings++;
fprintf(temp,"%d\n",Book->total_bookings);
fclose(temp);
break;
}
}

temp =fopen("Bookings.txt","a");

for(i=0;i<Book->total_avails;i++){
if(Book->avail[i].room[0].id==id){
// Book->total_bookings++;
fprintf(temp,"%s\n",Book->avail[i].name);
fprintf(temp,"%s\n",Book->avail[i].location);
fprintf(temp,"%s\n",Book->avail[i].description);
fprintf(temp,"%d\n",Book->avail[i].room[0].num_beds);
fprintf(temp,"%f\n",Book->avail[i].room[0].value);
fprintf(temp,"%s\n",Book->avail[i].room[0].season);
fprintf(temp,"%s\n",Book->avail[i].room[0].date);
fprintf(temp,"%d\n",Book->avail[i].room[0].id);
// fprintf(temp,"\n");

}
}
fclose(temp);
for(i=0;i<Book->total_avails;i++){
if(Book->avail[i].room[0].id==id){
return 1;

}

}

return 0;




}


void write_file_avails(book_ *Book){
FILE *temp;
int i;
int count;
int j;
int booked;
temp = fopen("Available.txt","w");
//fprintf(temp,"%d\n",Book->total_avails);


Book->total_avails=Book->total_hotels - Book->total_bookings;
fprintf(temp,"%d\n",Book->total_avails);
for(i=0;i< Book->total_hotels;i++){
booked=0;
for(j=0;j<Book->total_bookings;j++){
if(Book->hotels[i].room[0].id==Book->booking[j].room[0].id){
booked=1;
break;
}
}
if(booked==0){
fprintf(temp,"%s\n",Book->hotels[i].name);
fprintf(temp,"%s\n",Book->hotels[i].location);
fprintf(temp,"%s\n",Book->hotels[i].description);
fprintf(temp,"%d\n",Book->hotels[i].room[0].num_beds);
fprintf(temp,"%f\n",Book->hotels[i].room[0].value);
fprintf(temp,"%s\n",Book->hotels[i].room[0].season);
fprintf(temp,"%s\n",Book->hotels[i].room[0].date);
fprintf(temp,"%d\n",Book->hotels[i].room[0].id);
fprintf(temp,"\n");

}


}

fclose(temp);
}


void write_file_bookings(book_ *Book){
int i;
int count;
FILE *temp;
/* temp = fopen("Bookings.txt","r");
fscanf(temp,"%d",&Book->total_bookings);
fclose(temp);
//Book->total_bookings++;*/
temp =fopen("Bookings.txt","w");
//Book->total_bookings++;
//fprintf(temp,"%d\n",Book->total_bookings);
for(i=0;i< Book->total_bookings;i++){

fprintf(temp,"%s\n",Book->booking[i].name);
fprintf(temp,"%s\n",Book->booking[i].location);
fprintf(temp,"%s\n",Book->booking[i].description);
fprintf(temp,"%d\n",Book->booking[i].room[0].num_beds);
fprintf(temp,"%f\n",Book->booking[i].room[0].value);
fprintf(temp,"%s\n",Book->booking[i].room[0].season);
fprintf(temp,"%s\n",Book->booking[i].room[0].date);
fprintf(temp,"%d\n",Book->booking[i].room[0].id);
//fprintf(temp,"\n");
}
fclose(temp);
}


void search_book_id(int id,book_ *Book){
int i;
for(i=0;i<Book->total_bookings;i++){
if(Book->booking[i].room[0].id==id){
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
}
}
