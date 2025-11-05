#include <iostream>
#include <conio.h>
#include "base_mono.h"
#include <time.h>
using namespace std;
void registrar(int cant,int x,int y);
bool comparador(char nombre[30]);
void leer_archivo(int codigo,int pos);
void opc_compra(int cont_m, int pos);
int cantidad = 0;
int cont_movidas=0;
jugadores* player = new jugadores[cantidad];
int main(){
	int movi;
	system("Color 0d");
	system("title MONOPOLIO - ZAIN VIAMONTE");
	//system("textcolor  ")
	srand(time(NULL));
	titulo();  
	do{
		gotoxy(10,2);cout<<"CUANTOS JUGADORES JUGARAN : ";cin>>cantidad;
		if(cantidad > 5){
			gotoxy(50,2);cout<<"CANTIDAD NO PERMITIDA";
		}else if(cantidad <= 0){
			gotoxy(50,2);cout<<"CANTIDAD NO PERMITIDA";
		}else{
			break;
		}
	}while(true);
	for(int i = 0;i < cantidad;i++){
		system("cls");
		titulo();
		if(i < 3){
			registrar(i,74 + i,26);
		}else{
			registrar(i,76 + (i - 2),27);
		}
	}
	system("cls");
	table_d();
	figura_mono();
	dando_va();
	for(int t=0;t < cantidad;t++){
		player[t].mostrar();
	}
	while(true){
		for(int i = 0;i < cantidad;i++){
			player[i].nombre_a();
			player[i].mostrar();
			getch();
			movi = val_dado();
			player[i].mov_isquierda(movi);
			leer_archivo(player[i].v_pos_mov(),i);
			Sleep(200);
			opc_compra(player[i].v_pos_mov(),i);
			for(int i = 0;i < 18;i++){
				gotoxy(85,3 + i);cout<<"                                  ";
				Sleep(150);
			}
		}
	}
}
void registrar(int cant,int x,int y){
	char opcion;char nombre[30];int num = 2,aux;bool active = true;
	int selec = 3;
			gotoxy(50,2);cout<<"REGISTRO #"<<cant + 1<<endl;
			fflush(stdin);
			do{
				gotoxy(40,4);cout<<" INGRESE SU NOMBRE : ";cin.getline(nombre,30,'\n');
				if(comparador(nombre)){
					gotoxy(70,4);cout<<"ESTE NOMBRE YA EXISTE ";
				}else{
					break;
				}
			}while(true);
			//cout<<nombre<<endl;
			gotoxy(35,6);cout<<char(174)<<" A";
			gotoxy(75,6);cout<<"D "<<char(175);
			gotoxy(45,6);cout<<"- SELECIONE SU AVATAR -";
			for(int i = 0;i < 9;i++){
				if(lista_avatar[i] > 0){
					gotoxy(40 + (i * 4),9);cout<<char(lista_avatar[i])<<endl;
				}
			}
			do{	
				gotoxy(47 + (num * 2),9);cout<<">";
				gotoxy(49 + (num * 2),9);cout<<"<";
				opcion = getch();
				if(opcion == '\n' || opcion == '\r'){
					active = false;
				}else if(opcion == 'a'){
					aux = num;
					num -= 2;
					selec -= 1;
				}else if(opcion == 'd'){
					aux = num;
					num +=2;
					selec += 1;
				}
				gotoxy(47 + (aux * 2),9);cout<<" ";
				gotoxy(49 + (aux * 2),9);cout<<" ";
				Sleep(200);
			}while(active);
	player[cant].login_jugador(x,y,lista_avatar[selec],nombre);
	gotoxy(40,12);cout<<"GUARDANDO DATOS ";	
	for(int i = 0;i < 3;i++){
		gotoxy(58,12);cout<<"         ";
		for(int r = 0;r < 6;r++){
			gotoxy(58 + r,12);cout<<".";
			Sleep(200);
		}
	}
}

bool comparador(char nombre[30]){
	bool valor = false;
	for(int i = 0;i < cantidad;i++){
		if(player[i].comp_nombre(nombre))valor = true;
	}
	return valor;
}
void opc_compra(int cont_m, int pos){
	string opcion;
	gotoxy(85,17);cout<<"PRESIONA :: ";
	gotoxy(85,18);cout<<"1. COMPRAR ";
	gotoxy(85,19);cout<<"2. CUALQUIER TECLA OMITIR ";
	gotoxy(87,19);opcion = getch();
	//gotoxy(87,9);cout<<" :: ";cin>>opcion;
	if(opcion == "1"){
		if(player[pos].set_dinero() < propiedad.precio_casa){
			gotoxy(85,20);cout<<"NO TIENES ESTA CANTIDAD DE DINERO ";
			sleep(3);
			gotoxy(85,20);cout<<"                                   ";
		}else{
			player[pos].get_home(cont_m);
			gotoxy(85,20);cout<<"CASA COMPRADA CON EXITO ";
			sleep(3);
			gotoxy(85,20);cout<<"                         ";
		}
	}else{
		gotoxy(85,20);cout<<"PASANDO TURNO ";
		sleep(2);
		gotoxy(85,20);cout<<"              ";
	}
}
void leer_archivo(int codigo,int pos){
	gotoxy(85,13);cout<<"                             ";
	gotoxy(85,14);cout<<"                             ";
	gotoxy(85,15);cout<<"                             ";
	gotoxy(85,16);cout<<"                             ";
	//aux += letra; 
	//numero = atoi(numero);
	ifstream leer;
	switch(codigo){
			case 1: leer.open("propiedades\\1.txt");break;
			case 2: leer.open("propiedades\\2.txt");break;
			case 4: leer.open("propiedades\\4.txt");break;
			case 5: leer.open("propiedades\\5.txt");break;
			case 6: leer.open("propiedades\\6.txt");break;
			case 7: leer.open("propiedades\\7.txt");break;
			case 9: leer.open("propiedades\\9.txt");break;
			case 10: leer.open("propiedades\\10.txt");break;
			case 11: leer.open("propiedades\\11.txt");break;
			case 12: leer.open("propiedades\\12.txt");break;
			case 13: leer.open("propiedades\\13.txt");break;
			case 14: leer.open("propiedades\\14.txt");break;
			case 15: leer.open("propiedades\\15.txt");break;
			case 16: leer.open("propiedades\\16.txt");break;
			case 17: leer.open("propiedades\\17.txt");break;
			case 19: leer.open("propiedades\\19.txt");break;
			case 20: leer.open("propiedades\\20.txt");break;
			case 21: leer.open("propiedades\\21.txt");break;
			case 23: leer.open("propiedades\\23.txt");break;
			case 24: leer.open("propiedades\\24.txt");break;
			case 26: leer.open("propiedades\\26.txt");break;
			case 27: leer.open("propiedades\\27.txt");break;
			case 28: leer.open("propiedades\\28.txt");break;
			case 29: leer.open("propiedades\\29.txt");break;
			case 30: leer.open("propiedades\\30.txt");break;
			case 31: leer.open("propiedades\\31.txt");break;
			case 32: leer.open("propiedades\\32.txt");break;
			case 33: leer.open("propiedades\\33.txt");break;
			case 34: leer.open("propiedades\\34.txt");break;
			case 35: leer.open("propiedades\\35.txt");break;
		}
		if(!leer.is_open()){
			gotoxy(85,13);cout<<"error al abrir archivo"<<endl;
			sleep(1);
		}else{
			leer>>propiedad.nombre_casa>>propiedad.cobro_casa>>propiedad.precio_casa>>propiedad.hipoteca;
			leer.close();
			gotoxy(85,13);cout<<"NOMBRE: "<<propiedad.nombre_casa;
			gotoxy(85,14);cout<<"COBRO CASA : "<<propiedad.cobro_casa;
			gotoxy(85,15);cout<<"HIPOTECA CASA : "<<propiedad.hipoteca;
			gotoxy(85,16);cout<<"PRECIO CASA :"<<propiedad.precio_casa;
		}
}