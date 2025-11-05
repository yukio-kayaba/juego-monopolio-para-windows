#include <iostream>
#include <conio.h>
#include "base_mono.h"
#include <time.h>
using namespace std;
void registrar(int cant,int x,int y);
bool comparador(char nombre[30]);
void leer_archivo(int codigo,int pos);
void opc_compra(int cont_m, int pos);
void valor_compra_home(int pos);
void opc_pertenece(int pos_player,int pos_player_pago,int dat);
void generador_autoguardado();
void ganador_player(int conta);
int cantidad = 5;
int cont_movidas=0; 
jugadores* player = new jugadores[cantidad];
int main(){
	system("Color 70");
	system("title MONOPOLIO - ZAIN VIAMONTE");
	titulo(); 
	teqled_enter();
	titulo();
	do{
		gotoxy(45,2);cout<<"                              ";
		gotoxy(20,2);cout<<"CUANTOS JUGADORES JUGARAN ? : ";cin>>cantidad;
		if(cantidad > 5){
			gotoxy(50,2);cout<<"CANTIDAD NO PERMITIDA";
		}else if(cantidad <= 1){
			gotoxy(50,2);cout<<"CANTIDAD NO PERMITIDA";                                               
		}else{
			break;
		}
		sleep(1);
	}while(true);
	generador_autoguardado();
	int movi;
	//system("textcolor  ")
	srand(time(NULL));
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
	bool data = true;
	int aux,band = 0,aux2;
	while(true){
		for(int i = 0;i < cantidad;i++){
			data = true;
			band = 0;
			if(player[i].dato_eliminado() == false){
				player[i].nombre_a();
				player[i].mostrar();
				gotoxy(85,7);cout<<" LANZAR DADO ";getch();
				movi = val_dado();
				player[i].mov_isquierda(movi);
				leer_archivo(player[i].v_pos_mov(),i);
				Sleep(200);
				for(int r = 0;r < cantidad and band == 0;r++){
					if(player[r].dato_eliminado() == false){
						aux = player[r].set_comparador_home(player[i].v_pos_mov());  
						if(aux > player[r].get_cont_home()){
							aux = r;
						}else if(aux < player[r].get_cont_home()){
							if(i == r){
								valor_compra_home(i);
							}else{
								opc_pertenece(r,i,player[r].set_precio_home(aux));
							}
							data = false;
							band = 1;
						}
					}
				}
				aux2 = player[i].v_pos_mov();
				if(band == 0){
					if(aux2 == 3 or aux2 == 26 or aux2 == 8 or aux2 == 20){
						Sleep(400);
					}else{
						opc_compra(player[i].v_pos_mov(),i);
					}
				}
				for(int i = 0;i < 18;i++){
					gotoxy(85,3 + i);cout<<"                                  ";
					Sleep(150);
				}
				player[i].datos_guardado(i);
			}
			if(player[i].set_dinero() < 0){
				gotoxy(85,17);cout<<" DINERO =  0 ";
				gotoxy(85,17);cout<<" SERAS ELIMINADO ";
				sleep(5);
				player[i].eliminado_player();
				
				gotoxy(85,17);cout<<"                ";
				gotoxy(85,17);cout<<"                ";
			}
			
		}
		ganador_player(cantidad);
		
	}
	return  0;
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
void opc_pertenece(int pos_player,int pos_player_pago,int dat){
	int dinero;
	dinero = propiedad.cobro_casa * player[pos_player].precio_casa_pos(dat);
	gotoxy(85,17);cout<<" UPS :: ";
	gotoxy(85,18);cout<<" ESTA CASA TIENE PROPIETARIO ";
	gotoxy(85,19);cout<<" PAGARAS "<<dinero;
	player[pos_player_pago].decremento_dinero(dinero);
	player[pos_player].aumento_dinero(dinero);
	gotoxy(85,20);cout<<"PASANDO TURNO ";
		sleep(2);
	gotoxy(85,20);cout<<"              ";
}
void valor_compra_home(int pos){
	string opcion;
	gotoxy(85,17);cout<<" TU PROPIEDAD :: ";
	gotoxy(85,18);cout<<"1. AUMENTAR CASA  2. TERMINAR TU TURNO";	
	gotoxy(87,19);opcion = getch();
	if(opcion == "1"){
		player[pos].set_aumento_home();
	}else{
		gotoxy(85,20);cout<<"PASANDO TURNO ";
		sleep(2);
		gotoxy(85,20);cout<<"              ";
	}	
}
void leer_archivo(int codigo,int pos){
	int random = 1 + rand()%(15);
	gotoxy(85,13);cout<<"                             ";
	gotoxy(85,14);cout<<"                             ";
	gotoxy(85,15);cout<<"                             ";
	gotoxy(85,16);cout<<"                             ";
	//aux += letra; 
	//numero = atoi(numero);
	ifstream leer;
	if(codigo == 0){
		gotoxy(85,13);cout<<" SALIDA  GO";
	}else if(codigo ==  3 or codigo == 26){
		switch(random){
			case 1: leer.open("casualidad\\1.txt");break;
			case 2: leer.open("casualidad\\2.txt");break;
			case 3: leer.open("casualidad\\3.txt");break;
			case 4: leer.open("casualidad\\4.txt");break;
			case 5: leer.open("casualidad\\5.txt");break;
			case 6: leer.open("casualidad\\6.txt");break;
			case 7: leer.open("casualidad\\7.txt");break;
			case 8: leer.open("casualidad\\8.txt");break;
			case 9: leer.open("casualidad\\9.txt");break;
			case 10: leer.open("casualidad\\10.txt");break;
			case 11: leer.open("casualidad\\11.txt");break;
			case 12: leer.open("casualidad\\12.txt");break;
			case 13: leer.open("casualidad\\13.txt");break;
			case 14: leer.open("casualidad\\14.txt");break;
			case 15: leer.open("casualidad\\15.txt");break;
		}
		if(leer.fail()){
			gotoxy(85,13);cout<<"LA CARTA HA "<<endl;
			gotoxy(85,14);cout<<"SIDO BLOQUEADA ";
			sleep(1);
		}
		leer>>cartas.letra>>cartas.letra2>>cartas.letra3;
		leer.close();
		gotoxy(85,13);cout<<"TARJETA SUERTE ' CASUALIDAD ' ";
		gotoxy(85,14);cout<<cartas.letra;
		gotoxy(85,15);cout<<cartas.letra2;
		gotoxy(85,16);cout<<cartas.letra3;
		switch(random){
			case 1: player[pos].get_avanse_casu(10,true);break;
			case 2: player[pos].get_avanse_casu(14,true);break;
			case 3: player[pos].aumento_dinero(150);break;
			case 4: player[pos].get_avanse_casu(13,true);break;
			case 5: player[pos].aumento_dinero(100);break;
			case 6: player[pos].get_avanse_casu(18,false);break;
			case 7: player[pos].get_avanse_casu(37,true);break;
			case 8: player[pos].aumento_dinero(50);break;
			case 9: player[pos].get_tarjeta_carcel();break;
			case 10: player[pos].get_avanse_casu(10,true);
			case 11: player[pos].decremento_dinero(50 * cantidad);
					for(int i = 0;i < cantidad;i++){
						if(i != pos){
							player[i].aumento_dinero(50);
						}
					}
					break;
			case 12: player[pos].get_avanse_casu(player[pos].v_pos_mov() + 3,true);break;
			case 13: player[pos].decremento_dinero(15);break;
			case 14:
					if(player[pos].v_pos_mov()== 3){
						player[pos].get_avanse_casu(5,true);
					}else if(player[pos].v_pos_mov() == 26){
						player[pos].get_avanse_casu(32,true);
					}
					break;
			case 15:
					if(player[pos].v_pos_mov()== 3){
						player[pos].get_avanse_casu(5,true);
					}else if(player[pos].v_pos_mov() == 26){
						player[pos].get_avanse_casu(32,true);
					}
					break;
		}
		gotoxy(85,20);cout<<"EFECTO AGREGADO "<<endl;
	}else if(codigo == 8 or codigo == 20){
		gotoxy(85,13);cout<<" CARTA MAGIC 'ARCA COMUNAL'";
		switch(1 + rand()%(15)){
			case 1: leer.open("arca_comunal\\1.txt");
					player[pos].get_tarjeta_salida();
					break;
			case 2: leer.open("arca_comunal\\2.txt");
					player[pos].decremento_dinero(50.0);
					break;
			case 3: leer.open("arca_comunal\\3.txt");
					player[pos].aumento_dinero(100.0);
					break;
			case 4: leer.open("arca_comunal\\4.txt");
					player[pos].aumento_dinero(150.0);
					break;
			case 5: leer.open("arca_comunal\\5.txt");
					player[pos].decremento_dinero(50.0);
					break;
			case 6: leer.open("arca_comunal\\6.txt");
					player[pos].aumento_dinero(20.0);
					break;
			case 7: leer.open("arca_comunal\\7.txt");
					player[pos].decremento_dinero(100);
					break;
			case 8: leer.open("arca_comunal\\8.txt");
					player[pos].get_tarjeta_carcel();
					break;
			case 9: leer.open("arca_comunal\\9.txt");
					player[pos].aumento_dinero(25.0);
					break;
			case 10: leer.open("arca_comunal\\10.txt");
					player[pos].aumento_dinero(10 * cantidad);
					for(int i = 0;i < cantidad;i++){
						if(pos != i){
							player[i].decremento_dinero(10.0);
						}
					}
					break;
			case 11: leer.open("arca_comunal\\11.txt");
					player[pos].aumento_dinero(100.0);
					break;
			case 12: leer.open("arca_comunal\\12.txt");
					player[pos].aumento_dinero(50.0);
					break;
			case 13: leer.open("arca_comunal\\13.txt");
					player[pos].aumento_dinero(10.0);
					break;
			case 14: leer.open("arca_comunal\\14.txt");
					player[pos].decremento_dinero(player[pos].get_cont_home() * 40);
					gotoxy(85,18);cout<<"-"<<player[pos].get_cont_home() * 40;
					break;
			case 15: leer.open("arca_comunal\\15.txt");
					player[pos].get_avanse_go();
					break;
		}
		if(leer.fail()){
			gotoxy(85,13);cout<<"UPS MALA SUERTE "<<endl;
			gotoxy(85,14);cout<<" CARTA BLOQUEADA"<<endl;
			sleep(1);
		}
		leer>>cartas.letra>>cartas.letra2>>cartas.letra3;
		leer.close();
		//gotoxy(85,13);cout<<" ARCA COMUNAL";
		gotoxy(85,14);cout<<cartas.letra;
		gotoxy(85,15);cout<<cartas.letra2;
		gotoxy(85,16);cout<<cartas.letra3;
		gotoxy(85,20);cout<<"EFECTO AGREGADO "<<endl;
		
	}else{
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
			gotoxy(85,13);cout<<"UPS MALA SUERTE "<<endl;
			gotoxy(85,14);cout<<" ESTA BLOQUEADO"<<endl;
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
	sleep(4);
}
void generador_autoguardado(){
	ofstream generador_d;
	generador_d.open("datos//cantidad_j.txt",ios::out);
	if(generador_d.fail()){
		cout<<"error al cargar los datos ";
		exit(1);
	}
	generador_d<<cantidad; 
	generador_d.close();
}
void ganador_player(int conta){
	int aux = conta;
	int pos = 0;
	for(int i = 0;i < conta;i++){
		if(player[i].set_date_player()){
			aux -= 1; 
		}else{
			pos = i;
		}
	}
	if(aux == 1){
		player[pos].mostrando_nombre(40,15);
	}
}