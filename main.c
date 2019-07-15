

// Excellent rating with traders should give you price reductions.

// Generalizing the "union ratings" system: other people give you stuff based on what they can tell about you.
// But the question then becomes how they know anything about you.
// So when we "zoom in" to play the game like a text adventure,
// People should be "scanning" you, calling you & asking for identification,
// Matching you up with their databases, etc.

// If we're doing the "forward time travel" scenario,
// How do "unions" work? (Can we get them to work at all?)
// People send periodic broadcasts out in all directions @ speed of light,
// guaranteeing that in the future, everybody you meet should have recieved the broadcast,
// which contains your updated status?
// Idunno. Pretty iffy.

// struct man!
// each man knows his ship, which can change if he defects?..
// (so you can load up on men from defeated enemy ships?..
// but they might be traitors waiting for revenge...)
// Anyway every action on a ship must be performed by a man
// Each action takes so many turns to complete
// So you can be a "lone wolf" captain,
// But then your ship can only do one thing at a time
// (Or only those things which can be queued in the captain's computer or w/e)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define max(a,b) (a>b?a:b)
#define min(a,b) (a<b?a:b)
#define abs(a) (a>=0?a:-a)
#define swap(a,b) a^=b;b^=a;a^=b;

#define item_fuel 0
#define item_energy 1
#define item_bomb 2
#define item_maxfuel 3
#define item_maxenergy 4
#define item_maxbomb 5
#define item_pelt 6
#define item_ore 7
#define item_maxpelt 8
#define item_maxore 9
#define item_stealth 10
#define item_maxstealth 11
#define item_armor 12
#define item_rockproc 13
#define item_debrisproc 14
#define item_tractor 15
#define item_ram 16
#define items 17

#define groups 4
#define maxrating 100
#define minrating 0
struct group{
	char *name;
	int maxlove;
	int minlove;
};

struct rock{
	int item[items];
	int ore;
	struct rock *prev, *next;
};

struct ship{
	int item[items];
	int rating[groups];
	int hidden;
	int grabbed;
	int grabmoved;
	int stealthed;
	struct ship *prev, *next;
};

struct area{
	int debris;
	struct ship *ship;
	struct rock *rock;
};

int main(){
	int running=1;
	struct area area;
	struct ship ship;
	area.rocks=2;
	area.hadaliens=area.aliens=2;
	area.vessels=1;
	area.fighters=0;
	area.miners=1;
	area.debris=0;
	area.raided=0;
	ship.hidden=0;
	ship.fuel=ship.maxfuel=10;
	ship.energy=ship.maxenergy=8;
	ship.bombs=ship.maxbombs=4;
	ship.alienlove=0;
	ship.vessellove=0;
	ship.fighterlove=0;
	ship.minerlove=0;
	ship.pelts=0;
	ship.ore=0;
	ship.grabbed=0;
	ship.grabmoved=0;
	ship.armor=0;
	ship.stealth=0;
	ship.stealthed=0;
	srand(time(0));
	while(running){
		int pause=0;
		char ip[80];
		printf("\n :>>  /%i\\  {%i}  <%i>  [%i]  (%i)  :%i:  command=",area.aliens,area.vessels,area.fighters,area.miners,area.rocks,area.debris);
		gets(ip);
		if(strcmp(ip,"wait")==0){
			printf("You wait around awhile...\n",area.aliens);
		}else if(strcmp(ip,"save")==0){
			char fname[80];
			FILE *f;
			printf("SAVE TO FILE: ");
			gets(fname);
			if(f=fopen(fname,"w")){
				fprintf(f,"%i %i %i %i %i %i %i\n",
					area.rocks,
					area.hadaliens,
					area.aliens,
					area.vessels,
					area.fighters,
					area.miners,
					area.debris
				);
				fprintf(f,"%i %i %i %i %i %i %i %i %i %i %i %i %i %i %i %i %i %i\n",
					ship.maxfuel, ship.fuel,
					ship.maxenergy, ship.energy,
					ship.maxbombs, ship.bombs,
					ship.pelts, ship.ore, ship.hidden,
					ship.alienlove, ship.vessellove,
					ship.fighterlove, ship.minerlove,
					ship.grabbed, ship.grabmoved,
					ship.armor, ship.stealth,
					ship.stealthed
				);
				fclose(f);
			}else{
				printf("Couldn't open file \"%s\"!\n",fname);
			}
			pause=1;
		}else if(strcmp(ip,"load")==0){
			char fname[80];
			FILE *f;
			printf("LOAD FROM FILE: ");
			gets(fname);
			if(f=fopen(fname,"r")){
				fscanf(f,"%i %i %i %i %i %i %i\n",
					&area.rocks,
					&area.hadaliens,
					&area.aliens,
					&area.vessels,
					&area.fighters,
					&area.miners,
					&area.debris
				);
				fscanf(f,"%i %i %i %i %i %i %i %i %i %i %i %i %i %i %i %i %i %i\n",
					&ship.maxfuel, &ship.fuel,
					&ship.maxenergy, &ship.energy,
					&ship.maxbombs, &ship.bombs,
					&ship.pelts, &ship.ore, &ship.hidden,
					&ship.alienlove, &ship.vessellove,
					&ship.fighterlove, &ship.minerlove,
					&ship.grabbed, &ship.grabmoved,
					&ship.armor, &ship.stealth,
					&ship.stealthed
				);
				fclose(f);
			}else{
				printf("Couldn't open file \"%s\"!\n",fname);
			}
			pause=1;
		}else if(strcmp(ip,"demand fuel")==0){
			if(area.aliens==1){
				if(ship.alienlove==maxalienlove){
					ship.fuel=min(ship.maxfuel,ship.fuel+2);
					area.aliens=max(0,area.aliens-1);
					printf("You demand fuel from the alien in return for his life! You now have %i fuel. The alien warps to safety.\n",ship.fuel);
				}else{
					printf("But the aliens do not yet fear you!\n");
					pause=1;
				}
			}else if(area.aliens>0){
				printf("There's too many aliens for you to try bullying them around!\n");
				pause=1;
			}else{
				printf("But nobody's there...\n");
				pause=1;
			}
		}else if(strcmp(ip,"demand bomb")==0){
			if(area.aliens==1){
				if(ship.alienlove==maxalienlove){
					ship.bombs=min(ship.maxbombs,ship.bombs+2);
					area.aliens=max(0,area.aliens-1);
					printf("You demand a bomb from the alien in return for his life! You now have %i bombs. The alien warps to safety.\n",ship.bombs);
				}else{
					printf("But the aliens do not yet fear you!\n");
					pause=1;
				}
			}else if(area.aliens>0){
				printf("There's too many aliens for you to try bullying them around!\n");
				pause=1;
			}else{
				printf("But nobody's there...\n");
				pause=1;
			}
		}else if(strcmp(ip,"demand energy")==0){
			if(area.aliens==1){
				if(ship.alienlove==maxalienlove){
					ship.energy=min(ship.maxenergy,ship.energy+2);
					area.aliens=max(0,area.aliens-1);
					printf("You demand energy from the alien in return for his life! You now have %i energy. The alien warps to safety.\n",ship.energy);
				}else{
					printf("But the aliens do not yet fear you!\n");
					pause=1;
				}
			}else if(area.aliens>0){
				printf("There's too many aliens for you to try bullying them around!\n");
				pause=1;
			}else{
				printf("But nobody's there...\n");
				pause=1;
			}
		}else if(strcmp(ip,"buy fuel")==0){
			if(area.vessels>0){
				if(ship.vessellove>0){
					int a=3;
					if(ship.vessellove==maxvessellove){
						a=2;
						printf("The traders' union loves you so much they give you a discount!\n");
					}
					if(ship.ore>=a){
						ship.ore-=a;
						ship.fuel=min(ship.maxfuel,ship.fuel+4);
						printf("You give a trading vessel %i ore in return for 4 fuel! You now have %i ore and %i fuel.\n",a,ship.ore,ship.fuel);
					}else{
						printf("You try to trade, but you're too poor...\n");
						pause=1;
					}
				}else{
					printf("You try to trade, but the union of trading vessels hates you...\n");
					pause=1;
				}
			}else{
				printf("You try to trade, but nobody's there...\n");
				pause=1;
			}
		}else if(strcmp(ip,"buy stealth")==0){
			if(area.vessels>0){
				if(ship.vessellove==maxvessellove){
					if(ship.ore>=10){
						ship.ore-=10;
						ship.stealth=5;
						printf("You give a trading vessel 10 ore in return for stealth technology! You now have %i ore.\n",ship.ore);
					}else{
						printf("You try to trade, but you're too poor...\n");
						pause=1;
					}
				}else{
					printf("You try to trade, but the union of trading vessels doesn't like you enough...\n");
					pause=1;
				}
			}else{
				printf("You try to trade, but nobody's there...\n");
				pause=1;
			}
		}else if(strcmp(ip,"buy armor")==0){
			if(area.vessels>0){
				if(ship.vessellove==maxvessellove){
					if(ship.ore>=10){
						ship.ore-=10;
						ship.armor=1;
						printf("You give a trading vessel 10 ore in return for armor plating! You now have %i ore.\n",ship.ore);
					}else{
						printf("You try to trade, but you're too poor...\n");
						pause=1;
					}
				}else{
					printf("You try to trade, but the union of trading vessels doesn't like you enough...\n");
					pause=1;
				}
			}else{
				printf("You try to trade, but nobody's there...\n");
				pause=1;
			}
		}else if(strcmp(ip,"buy vessel maxfuel")==0){
			if(area.vessels>0){
				if(ship.vessellove==maxvessellove){
					if(ship.ore>=10){
						ship.ore-=10;
						ship.maxfuel+=4;
						printf("You give a trading vessel 10 ore in return for extending your maximum fuel capacity by 4! You now have %i ore and %i energy max.\n",ship.ore,ship.maxenergy);
					}else{
						printf("You try to trade, but you're too poor...\n");
						pause=1;
					}
				}else{
					printf("You try to trade, but the union of trading vessels doesn't like you enough...\n");
					pause=1;
				}
			}else{
				printf("You try to trade, but nobody's there...\n");
				pause=1;
			}
		}else if(strcmp(ip,"buy vessel maxenergy")==0){
			if(area.vessels>0){
				if(ship.vessellove==maxvessellove){
					if(ship.ore>=10){
						ship.ore-=10;
						ship.maxenergy+=2;
						printf("You give a trading vessel 10 ore in return for extending your maximum energy capacity by 2! You now have %i ore and %i energy max.\n",ship.ore,ship.maxenergy);
					}else{
						printf("You try to trade, but you're too poor...\n");
						pause=1;
					}
				}else{
					printf("You try to trade, but the union of trading vessels doesn't like you enough...\n");
					pause=1;
				}
			}else{
				printf("You try to trade, but nobody's there...\n");
				pause=1;
			}
		}else if(strcmp(ip,"buy fighter maxbombs")==0){
			if(area.fighters>0){
				if(ship.fighterlove==maxfighterlove){
					if(ship.pelts>=10){
						ship.pelts-=10;
						ship.maxbombs+=2;
						printf("You give a fighter 10 pelts in return for extending your maximum bomb capacity by 2! You now have %i pelts and %i bombs max.\n",ship.pelts,ship.maxbombs);
					}else{
						printf("You try to trade, but you're too poor...\n");
						pause=1;
					}
				}else{
					printf("You try to trade, but the union of fighter pilots doesn't like you enough...\n");
					pause=1;
				}
			}else{
				printf("You try to trade, but nobody's there...\n");
				pause=1;
			}
		}else if(strcmp(ip,"buy vessel energy")==0){
			if(area.vessels>0){
				if(ship.vessellove>=0){
					if(ship.ore>=4){
						ship.ore-=4;
						ship.energy=min(ship.maxenergy,ship.energy+3);
						printf("You trade 4 ore for 3 energy from a trading vessel. You now have %i ore and %i energy.\n",ship.ore,ship.energy);
						ship.vessellove=min(maxvessellove,ship.vessellove+1);
						printf("Your standing with the traders' union improves to %i.\n",ship.vessellove);
					}else{
						printf("You try to trade, but you're too poor...\n");
						pause=1;
					}
				}else{
					printf("You try to trade, but the union of trading vessels hates you...\n");
					pause=1;
				}
			}else{
				printf("You try to trade, but nobody's there...\n");
				pause=1;
			}
		}else if(strcmp(ip,"buy vessel bombs")==0){
			if(area.vessels>0){
				if(ship.vessellove>=0){
					if(ship.ore>=4){
						ship.ore-=4;
						ship.bombs=min(ship.maxbombs,ship.bombs+2);
						printf("You trade 4 ore for 2 bombs from a trading vessel. You now have %i ore and %i bombs.\n",ship.ore,ship.bombs);
						ship.vessellove=min(maxvessellove,ship.vessellove+1);
						printf("Your standing with the traders' union improves to %i.\n",ship.vessellove);
					}else{
						printf("You try to trade, but you're too poor...\n");
						pause=1;
					}
				}else{
					printf("You try to trade, but the union of trading vessels hates you...\n");
					pause=1;
				}
			}else{
				printf("You try to trade, but nobody's there...\n");
				pause=1;
			}
		}else if(strcmp(ip,"buy fighter energy")==0){
			if(area.fighters>0){
				if(ship.fighterlove>=0){
					if(ship.pelts>=4){
						ship.pelts-=4;
						ship.energy=min(ship.maxenergy,ship.energy+2);
						printf("You trade 4 pelts for 2 energy from a fighter. You now have %i pelts and %i energy.\n",ship.pelts,ship.energy);
					}else{
						printf("You try to trade, but you're too poor...\n");
						pause=1;
					}
				}else{
					printf("You try to trade, but the union of fighter pilots hates you...\n");
					pause=1;
				}
			}else{
				printf("You try to trade, but nobody's there...\n");
				pause=1;
			}
		}else if(strcmp(ip,"buy fighter bombs")==0){
			if(area.fighters>0){
				if(ship.fighterlove>=0){
					if(ship.pelts>=4){
						ship.pelts-=4;
						ship.bombs=min(ship.maxbombs,ship.bombs+2);
						printf("You trade 4 pelts for 3 bombs from a fighter. You now have %i pelts and %i bombs.\n",ship.pelts,ship.bombs);
					}else{
						printf("You try to trade, but you're too poor...\n");
						pause=1;
					}
				}else{
					printf("You try to trade, but the union of fighter pilots hates you...\n");
					pause=1;
				}
			}else{
				printf("You try to trade, but nobody's there...\n");
			}
		}else if(strcmp(ip,"give pelt")==0){
			if(area.fighters>0){
				if(ship.pelts>=1){
					ship.pelts=max(0,ship.pelts-1);
					ship.fighterlove=min(maxfighterlove,ship.fighterlove+1);
					printf("You donate an alien pelt to the fighters' union, increasing your standing by 1 to %i. %i pelts remaining.\n",ship.fighterlove,ship.pelts);
				}else{
					printf("You try to trade, but you're too poor...\n");
					pause=1;
				}
			}else{
				printf("You try to trade, but nobody's there...\n");
				pause=1;
			}
		}else if(strcmp(ip,"give pelts")==0){
			if(area.fighters>0){
				if(ship.pelts>=4){
					ship.pelts=max(0,ship.pelts-4);
					ship.fighterlove=min(maxfighterlove,ship.fighterlove+5);
					printf("You donate 4 alien pelts to the fighters' union, increasing your standing by 5 to %i. %i pelts remaining.\n",ship.fighterlove,ship.pelts);
				}else{
					printf("You try to trade, but you're too poor...\n");
					pause=1;
				}
			}else{
				printf("You try to trade, but nobody's there...\n");
				pause=1;
			}
		}else if(strcmp(ip,"give ore")==0){
			if(area.miners>0){
				if(ship.ore>=2){
					ship.ore=max(0,ship.ore-2);
					ship.minerlove=min(maxminerlove,ship.minerlove+3);
					printf("You donate 2 ore to the miners' union, increasing your standing by 3 to %i. %i ore remaining.\n",ship.minerlove,ship.ore);
				}else{
					printf("You try to trade, but you're too poor...\n");
					pause=1;
				}
			}else{
				printf("You try to trade, but nobody's there...\n");
				pause=1;
			}
		}else if(strcmp(ip,"beg")==0){
			if(area.miners>0){
				if(ship.minerlove==maxminerlove){
					ship.energy=min(ship.energy+1,ship.maxenergy);
					ship.bombs=min(ship.bombs+1,ship.maxbombs);
					ship.fuel=min(ship.fuel+1,ship.maxfuel);
					ship.minerlove--;
					printf("As a token of their union's gratitude, the miners in this area give you 1 energy, 1 bomb, and 1 fuel. You now have %i energy, %i bombs, and %i fuel.\n",ship.energy,ship.bombs,ship.fuel);
					printf("...The union reduces your standing by 1 so you don't abuse this ability.\n");
				}else{
					printf("You need a miners' union rating of %i to use this ability!\n",maxminerlove);
					pause=1;
				}
			}else{
				printf("There's no miners around.\n");
				pause=1;
			}
		}else if(strcmp(ip,"drop")==0){
			if(ship.grabbed==1){
				ship.grabbed=0;
				area.rocks++;
				printf("You release the rock from your tractor beam's grasp.");
				if(ship.grabmoved>0&&area.miners>0&&ship.stealthed<=0){
					ship.minerlove=min(maxminerlove,ship.minerlove+area.miners);
					printf(" The miners are delighted with your offering! Your rating with the miners' union improves by %i to %i.",area.miners,ship.minerlove);
				}
				printf("\n");
			}else if(ship.grabbed==2){
				ship.grabbed=0;
				area.aliens++;
				printf("You release the alien from your tractor beam's grasp.");
				if(ship.grabmoved>0){
					area.hadaliens++;
				}
				if(ship.grabmoved>0&&area.fighters>0&&ship.stealthed<=0){
					ship.fighterlove=min(maxfighterlove,ship.fighterlove+area.fighters);
					printf(" The fighter pilots are delighted with your offering! Your rating with the fighters' union improves by %i to %i.",area.fighters,ship.fighterlove);
				}
				printf("\n");
			}else if(ship.grabbed==3){
				ship.grabbed=0;
				area.vessels++;
				printf("You release the trading vessel from your tractor beam's grasp.");
				if(ship.grabmoved>0&&ship.stealthed<=0){
					ship.vessellove=min(maxvessellove,ship.vessellove+ship.grabmoved);
					printf(" The trader thanks you for the lift! Your rating with the traders' union improves by %i to %i.",ship.grabmoved,ship.vessellove);
				}
				printf("\n");
			}else if(ship.grabbed==4){
				ship.grabbed=0;
				area.fighters++;
				printf("You release the fighter from your tractor beam's grasp.");
				if(ship.grabmoved&&area.aliens>0&&ship.stealthed<=0){
					ship.fighterlove=min(maxfighterlove,ship.fighterlove+area.aliens);
					printf(" The pilot thanks you and excitedly joins the fray! Your rating with the fighters' union improves by %i to %i.",area.aliens,ship.fighterlove);
				}
				printf("\n");
			}else if(ship.grabbed==5){
				ship.grabbed=0;
				area.miners++;
				printf("You release the miner from your tractor beam's grasp.");
				if(ship.grabmoved&&area.rocks>0&&ship.stealthed<=0){
					ship.minerlove=min(maxminerlove,ship.minerlove+area.rocks);
					printf(" The pilot thanks you and heads off towards the rocks nearby! Your rating with the miners' union improves by %i to %i.",area.rocks,ship.minerlove);
				}
				printf("\n");
			}else{
				printf("But you had nothing in your tractor beam!\n");
			}
			ship.grabmoved=0;
			pause=1;
		}else if(strcmp(ip,"grab rock")==0){
			if(ship.grabbed>0){
				printf("But your tractor beam is busy! Drop that first.\n");
				pause=1;
			}else{
				if(area.rocks>0){
					area.rocks--;
					ship.grabbed=1;
					ship.grabmoved=0;
					printf("You snatch a rock with your ship's tractor beam! It expresses no opinion about the matter.\n");
				}else{
					printf("There are no rocks to grab!\n");
					pause=1;
				}
			}
		}else if(strcmp(ip,"grab alien")==0){
			if(ship.grabbed>0){
				printf("But your tractor beam is busy! Drop that first.\n");
				pause=1;
			}else{
				if(area.aliens>0){
					area.aliens--;
					ship.grabbed=2;
					ship.grabmoved=0;
					printf("You snatch an alien with your ship's tractor beam! He's not too happy about that...\n");
				}else{
					printf("There are no aliens to grab!\n");
					pause=1;
				}
			}
		}else if(strcmp(ip,"grab vessel")==0){
			if(ship.grabbed>0){
				printf("But your tractor beam is busy! Drop that first.\n");
				pause=1;
			}else{
				if(area.vessels>0){
					area.vessels--;
					ship.grabbed=3;
					ship.grabmoved=0;
					printf("You snatch a vessel with your ship's tractor beam! The trader thanks you for the lift!\n");
				}else{
					printf("There are no vessels to grab!\n");
					pause=1;
				}
			}
		}else if(strcmp(ip,"grab fighter")==0){
			if(ship.grabbed>0){
				printf("But your tractor beam is busy! Drop that first.\n");
				pause=1;
			}else{
				if(area.fighters>0){
					area.fighters--;
					ship.grabbed=4;
					ship.grabmoved=0;
					printf("You snatch a fighter with your ship's tractor beam! The pilot is shocked.\n");
				}else{
					printf("There are no fighters to grab!\n");
					pause=1;
				}
			}
		}else if(strcmp(ip,"grab miner")==0){
			if(ship.grabbed>0){
				printf("But your tractor beam is busy! Drop that first.\n");
				pause=1;
			}else{
				if(area.miners>0){
					area.miners--;
					ship.grabbed=5;
					ship.grabmoved=0;
					printf("You snatch a miner with your ship's tractor beam! The miner is stoic about it.\n");
				}else{
					printf("There are no miners to grab!\n");
					pause=1;
				}
			}
		}else if(strcmp(ip,"unhide")==0){
			printf("You decide not to hide behind anything.\n");
			ship.hidden=0;
			pause=1;
		}else if(strcmp(ip,"hide rock")==0){
			if(area.rocks<=0){
				printf("But there is nothing to hide behind!\n");
			}else{
				ship.hidden=1;
				printf("You hide behind a rock!\n");
			}
			pause=1;
		}else if(strcmp(ip,"hide alien")==0){
			if(area.aliens<=0){
				printf("But there is nobody to hide behind!\n");
			}else{
				ship.hidden=2;
				printf("You hide behind an alien! ...how cunning.\n");
			}
			pause=1;
		}else if(strcmp(ip,"hide vessel")==0){
			if(area.vessels<=0){
				printf("But there is nobody to hide behind!\n");
			}else{
				ship.hidden=3;
				printf("You hide behind a trading vessel! ...you cold bastard.\n");
			}
			pause=1;
		}else if(strcmp(ip,"hide fighter")==0){
			if(area.fighters<=0){
				printf("But there is nobody to hide behind!\n");
			}else{
				ship.hidden=4;
				printf("You hide behind a fighter! ...you hear him calling you a wuss over public comm.\n");
			}
			pause=1;
		}else if(strcmp(ip,"hide miner")==0){
			if(area.miners<=0){
				printf("But there is nobody to hide behind!\n");
			}else{
				ship.hidden=5;
				printf("You hide behind an miner! ...poor guy.\n");
			}
			pause=1;
		}else if(strcmp(ip,"ram")==0){
			if(area.aliens>0){
				int a=min(2,area.aliens);
				if(ship.hidden>0){
					ship.hidden=0;
					printf("You come flying out of hiding... ");
				}
				ship.alienlove=min(maxalienlove,ship.alienlove+a);
				ship.pelts+=a;
				area.debris+=a;
				area.aliens-=a;
				printf("SCHWACK! You ram %i aliens. %i left! You now have %i alien pelts. Aliens' fear of you now at %i.\n",a,area.aliens,ship.pelts,ship.alienlove);
				if(area.fighters>0){
					printf("The fighter pilots cheer over the public comm! Your stunt was so cool, they've forgetten to be pissed you're doing their job.\n");
				}
			}else{
				printf("...but there was nobody there to ram.\n");
				pause=1;
			}
		}else if(strcmp(ip,"laser")==0||strcmp(ip,"shoot alien")==0){
			if(area.aliens>0){
				area.aliens=max(0,area.aliens-1);
				ship.alienlove=min(maxalienlove,ship.alienlove+1);
				ship.pelts++;
				area.debris++;
				printf("BAM! An alien explodes. %i left! You collect your %ith alien pelt. Aliens' fear of you now at %i.\n",area.aliens,ship.pelts,ship.alienlove);
				if(ship.stealthed<=0){
					if(area.fighters>0){
						ship.fighterlove=max(minfighterlove,ship.fighterlove-1);
						printf("Killing off aliens pisses off the fighter pilots! (That's *their* job.) Your standing with their union is now %i.\n",ship.fighterlove);
					}
				}
			}else{
				printf("...but there was nobody there to shoot.\n");
				pause=1;
			}
		}else if(strcmp(ip,"shoot rock")==0){
			if(area.rocks>0){
				int r=rand()%3;
				area.rocks=max(0,area.rocks-1);
				area.debris++;
				printf("BAM! You shot a rock. %i left!",area.rocks);
				if(r==0){
					printf(" ...Found energy!");
					ship.energy=min(ship.energy+1,ship.maxenergy);
				}else if(r==1){
					printf(" ...Found bomb!");
					ship.bombs=min(ship.bombs+1,ship.maxbombs);
				}
				printf("\n");
				if(ship.stealthed<=0){
					if(area.miners>0){
						ship.minerlove=max(minminerlove,ship.minerlove-1);
						printf("Shooting rocks pisses off the miners! Your standing with their union is now %i.\n",ship.minerlove);
					}
				}
			}
		}else if(strcmp(ip,"shoot vessel")==0){
			if(area.vessels>0){
				area.vessels=max(0,area.vessels-1);
				area.debris++;
				printf("BAM! A trading vessel explodes. %i left!\n",area.vessels);
				if(ship.stealthed<=0){
					ship.vessellove=max(minvessellove,ship.vessellove-4);
					printf("Your standing with the trading union is now %i.\n",ship.vessellove);
				}
			}else{
				printf(" ...but there was nobody there to shoot.\n");
				pause=1;
			}
		}else if(strcmp(ip,"shoot fighter")==0){
			if(area.fighters>0){
				area.fighters=max(0,area.fighters-1);
				area.debris++;
				printf("BAM! A fighter explodes. %i left!\n",area.fighters);
				if(ship.stealthed<=0){
					ship.fighterlove=max(minfighterlove,ship.fighterlove-4);
					printf("Your standing with the fighter pilots' union is now %i.\n",ship.fighterlove);
				}
			}else{
				printf("...but there was nobody there to shoot.\n");
				pause=1;
			}
		}else if(strcmp(ip,"shoot miner")==0){
			if(area.miners>0){
				area.miners=max(0,area.miners-1);
				area.debris++;
				printf("BAM! A miner explodes. %i left!\n",area.miners);
				if(ship.stealthed<=0){
					ship.minerlove=max(minminerlove,ship.minerlove-4);
					printf("Your standing with the miners' union is now %i.\n",ship.minerlove);
				}
			}else{
				printf("...but there was nobody there to shoot.\n");
				pause=1;
			}
		}else if(strcmp(ip,"mine")==0){
			if(area.rocks>0){
				int ore=rand()%3;
				if(ship.minerlove==maxminerlove){
					printf("The miners' union loves you so much, you are more efficient at mining.\n");
					ore=rand()%4;
				}
				area.rocks=max(0,area.rocks-1);
				ship.ore+=ore;
				printf("You process a rock for %i ore. You now have %i ore.",ore,ship.ore);
				printf(" %i rocks left in the area.\n",area.rocks);
				if(ship.stealthed<=0){
					if(area.miners>0){
						ship.minerlove=max(minminerlove,ship.minerlove-4);
						printf("The miners are PISSED! You stole \"their\" ore right in front of them! Your standing with their union is now %i.\n",ship.minerlove);
					}
				}
			}else{
				printf("There are no rocks to mine.\n");
				pause=1;
			}
		}else if(strcmp(ip,"bomb")==0){
			if(ship.bombs<=0){
				printf("But you have no bombs!\n");
				pause=1;
			}else{
				ship.bombs=max(0,ship.bombs-1);
				area.debris=max(0,area.debris-2);
				printf("KABONG! ");
				if(area.aliens>0){
					int a=min(area.aliens,4);
					area.aliens-=a;
					ship.alienlove=min(maxalienlove,ship.alienlove+a);
					printf("Aliens explode all over the place! %i left! Aliens' fear of you now at %i.\n",area.aliens,ship.alienlove);
					printf("There are no alien pelts to collect because the explosion vapourized them all.\n");
					if(ship.stealthed<=0){
						if(area.fighters>0){
							ship.fighterlove=max(minfighterlove,ship.fighterlove-a);
							printf("Killing off aliens pisses off the fighter pilots! Your standing with their union is now %i.\n",ship.fighterlove);
						}
					}
				}
				printf("The explosion cleared some debris from this area! %i debris remaining. %i bombs remaining.\n",area.debris,ship.bombs);
			}
		}else if(strcmp(ip,"raid alien")==0){
			if(area.aliens>0){
				if(area.raided==0){
					int r=rand()%6;
					printf("You send a commando in a spacesuit to raid an alien ship.");
					if(r==0){
						ship.pelts+=2;
						printf(" He fought & skinned 2 aliens! You now have %i pelts.",ship.pelts);
					}else if(r==1){
						ship.stealth=5;
						printf(" He found some stealth technology!");
					}else if(r==2){
						ship.armor=1;
						printf(" He found some armor plating!");
					}else if(r==3){
						ship.energy=min(ship.maxenergy,ship.energy+1);
						printf(" He found some energy! You now have %i.",ship.energy);
					}else if(r==4){
						ship.bombs=min(ship.maxbombs,ship.bombs+1);
						printf(" He found a bomb! You now have %i.",ship.bombs);
					}else if(r==5){
						ship.fuel=min(ship.maxfuel,ship.fuel+2);
						printf(" He stole some fuel! You now have %i.",ship.fuel);
					}
					area.raided=1;
					printf("\n");
				}else{
					printf("You have already raided in this area -- the aliens are now on guard!\n");
					pause=1;
				}
			}else{
				printf("No aliens to be found!\n");
				pause=1;
			}
		}else if(strcmp(ip,"stealth")==0){
			if(ship.stealth<=0){
				printf("But you have no stealth!\n");
				pause=1;
			}else if(ship.stealthed>0){
				printf("But you're already stealthed!\n");
				pause=1;
			}else{
				ship.stealth=max(0,ship.stealth-1);
				ship.stealthed=1;
				printf("STEALTH MODE ACTIVATED! %i uses remaining!\n",ship.stealth);
				pause=1;
			}
		}else if(strcmp(ip,"quit")==0||strcmp(ip,"exit")==0){
			printf(" ** You quit. **\n");
			running=0;
			pause=1;
		}else if(strcmp(ip,"scan")==0){
			printf("E=%i/%i B=%i/%i F=%i/%i\n",ship.energy,ship.maxenergy,ship.bombs,ship.maxbombs,ship.fuel,ship.maxfuel);
			printf("O=%i P=%i\n",ship.ore,ship.pelts);
			printf("AU=%i VU=%i FU=%i MU=%i\n",ship.alienlove,ship.vessellove,ship.fighterlove,ship.minerlove);
			printf("ship.hidden=%i; ship.grabbed=%i; ship.grabmoved=%i;\n",ship.hidden,ship.grabbed,ship.grabmoved);
			printf("ship.stealth=%i; ship.armor=%i; ship.stealthed=%i; area.raided=%i;\n",ship.stealth,ship.armor,ship.stealthed,area.raided);
			pause=1;
		}else if(strcmp(ip,"warp")==0){
			if(ship.fuel<=0){
				ship.energy=max(0,ship.energy-1);
				printf("WARNING! You have no fuel, so you use energy instead! %i remaining! Preparing to warp!\n",ship.energy);
			}else{
				ship.fuel=max(0,ship.fuel-1);
				printf("Preparing to warp! %i fuel remaining.\n",ship.fuel);
			}
		}else{
			printf("SAY WHAT!\n");
			pause=1;
		}
		if(!pause){
			int hidden=ship.hidden;
			if(ship.stealthed>0)hidden=100;
			if(area.fighters>0){
				if(area.aliens>0&&ship.fighterlove>minfighterlove){
					area.aliens=max(0,area.aliens-1);
					area.debris++;
					printf("PZOIT! A fighter pilot shoots down an alien! %i left.\n",area.aliens);
				}else if(ship.fighterlove<0){
					if(ship.fighterlove==minfighterlove){
						printf("ALERT! The union of fighter pilots hates you so much, they'll ignore aliens in their attempt to gun you down! A fighter attempts to shoot your ship!..\n");
					}else{
						printf("ALERT! The union of fighter pilots hates you, so a fighter attempts to shoot your ship!..\n");
					}
					if(hidden==1){
						if(area.rocks>0){
							area.rocks=max(0,area.rocks-1);
							area.debris++;
							printf("PZOIT! The shot hits the rock you were hiding behind. %i rocks remain in the area!\n",area.rocks);
						}else{
							printf("You look pretty silly, trying to hide behind a rock when there aren't any there...\n");
							hidden=0;
						}
					}else if(hidden==2){
						if(area.aliens>0){
							area.aliens=max(0,area.aliens-1);
							area.debris++;
							printf("PZOIT! The shot hits the alien you were hiding behind. %i aliens remain in the area!\n",area.aliens);
						}else{
							printf("You look pretty silly, trying to hide behind an alien when there aren't any there...\n");
							hidden=0;
						}
					}else if(hidden==3){
						if(area.vessels>0){
							area.vessels=max(0,area.vessels-1);
							area.debris++;
							printf("PZOIT! The shot hits the defenseless trading vessel you were hiding behind. %i vessels remain in the area!\n",area.vessels);
						}else{
							printf("You look pretty silly, trying to hide behind a trading vessel when there aren't any there...\n");
							hidden=0;
						}
					}else if(hidden==4){
						printf("You know the fighter you're hiding behind is just going to shoot you, right?..\n");
					}else if(hidden==5){
						if(area.miners>0){
							area.miners=max(0,area.miners-1);
							area.debris++;
							printf("PZOIT! The shot hits the miner you were hiding behind. %i miners remain in the area!\n",area.miners);
						}else{
							printf("You look pretty silly, trying to hide behind a miner when there aren't any there...\n");
							hidden=0;
						}
					}else if(hidden==100){
						printf("Your stealth fools the fighters, who are confused.\n");
					}
					if(hidden==0||hidden==4){
						if(area.fighters==1&&ship.armor>0){
							printf("The fighter's shots can't get past your armor!\n");
						}else{
							ship.energy=max(0,ship.energy-1);
							printf("PZOIT! The shot hits your ship dead on.");
							if(area.vessels>0&&ship.vessellove<0){
								printf(" You hear the trading vessels cheering over public comm, because their union hates you too...");
							}
							printf(" %i energy remaining.\n",ship.energy);
						}
					}
				}
			}
			if(area.aliens>0){
				if(hidden==1){
					if(area.rocks>0){
						area.rocks=max(0,area.rocks-1);
						area.debris++;
						printf("BANG! An alien shoots the rock you were hiding behind! %i rocks remain in the area!\n",area.rocks);
					}else{
						printf("You look pretty silly, trying to hide behind a rock when there aren't any there...\n");
						hidden=0;
					}
				}else if(hidden==2){
					printf("You know the alien you're hiding behind is just going to shoot you, right?..\n");
				}else if(hidden==3){
					if(area.vessels>0){
						area.vessels=max(0,area.vessels-1);
						area.debris++;
						printf("BANG! An alien shoots the defenseless trading vessel you were hiding behind! %i vessels remain in the area!\n",area.vessels);
					}else{
						printf("You look pretty silly, trying to hide behind a trading vessel when there aren't any there...\n");
						hidden=0;
					}
				}else if(hidden==4){
					if(area.fighters>0){
						area.fighters=max(0,area.fighters-1);
						area.debris++;
						printf("BANG! An alien shoots down the fighter you were hiding behind! %i fighters remain in the area!\n",area.fighters);
					}else{
						printf("You look pretty silly, trying to hide behind a fighter when there aren't any there...\n");
						hidden=0;
					}
				}else if(hidden==5){
					if(area.miners>0){
						area.miners=max(0,area.miners-1);
						area.debris++;
						printf("BANG! An alien shoots down the miner you were hiding behind! %i miners remain in the area!\n",area.miners);
					}else{
						printf("You look pretty silly, trying to hide behind a miner when there aren't any there...\n");
						hidden=0;
					}
				}else if(hidden==100){
					printf("Your stealth fools the aliens, who are confused.\n");
				}
				if(hidden==0||hidden==2){
					if(area.aliens==1&&ship.armor>0){
						printf("The alien's shots can't get past your armor!\n");
					}else{
						ship.energy=max(0,ship.energy-1);
						ship.alienlove=max(minalienlove,ship.alienlove-1);
						printf("AN ALIEN SHOOTS YOU! %i energy remaining! Aliens' fear of you now at %i.\n",ship.energy,ship.alienlove);
					}
				}
			}
			if(area.fighters>0&&area.aliens<=0){
				if(ship.fighterlove<0){
					printf("This area has been cleared of aliens, but the fighter pilots stick around to fight you!\n");
				}else{
					area.fighters=0;
					printf("This area has been cleared of aliens! The fighter pilots congratulate each other and warp out of the area, looking for another battle.\n");
				}
			}
			if(area.miners>0){
				if(area.debris>0){
					if(ship.minerlove>=0||ship.stealthed>0){
						area.debris=max(0,area.debris-1);
						printf("The miners collect some debris for their own strange purposes... %i debris remaining.\n",area.debris);
					}else{
						printf("The miners' union hates you, so the miners decide not to clear this area of debris. Just to mess with you.\n");
					}
				}
				if(area.rocks>0){
					area.rocks=max(0,area.rocks-1);
					printf("The miners process a rock for ore. %i rocks remain.\n",area.rocks);
				}
			}
			ship.hidden=0;
			ship.stealthed=0;
		}
		if(strcmp(ip,"warp")==0){
			int aliens=(ship.alienlove==minalienlove?area.aliens:0);
			ship.grabmoved++;
			if(area.vessels>0&&ship.stealthed<=0){
				if(area.aliens>0){
					if(area.fighters<=0){
						ship.vessellove=max(minvessellove,ship.vessellove-area.vessels);
						printf("You've left %i trading vessels to fend for themselves against the aliens! The traders' union is pissed, and lowers your rating by %i to %i.\n",area.vessels,area.vessels,ship.vessellove);
					}
				}else if(area.hadaliens>0){
					ship.vessellove=min(maxvessellove,ship.vessellove+area.vessels);
					printf("You've saved %i trading vessels from aliens! The traders' union raises your rating by %i to %i.\n",area.vessels,area.vessels,ship.vessellove);
				}
			}
			if(area.debris>=4){
				printf("There's so much debris in this area, you collide with some as you warp, ");
				if(ship.armor>0){
					ship.armor=0;
					printf(" and your ship's armor is knocked off!");
				}else{
					ship.energy=max(0,ship.energy-area.debris/4);
					printf(" losing %i energy! %i energy remaining.",area.debris/4,ship.energy);
				}
			}else{
				printf("You warp!");
			}
			area.hadaliens=area.aliens=(rand()%7)+aliens;
			area.rocks=(rand()%4);
			area.vessels=(rand()%2);
			area.fighters=(rand()%3);
			area.miners=(rand()%3);
			area.debris=0;
			area.raided=0;
			if(ship.alienlove==minalienlove){
				printf(" The aliens have no fear of you whatsoever: they follow you through the warp!!");
			}
			printf("\n");
			pause=1;
		}
		if(ship.energy<=0){
			printf(" ** You are dead. **\n");
		}
	}
	return 0;
}
