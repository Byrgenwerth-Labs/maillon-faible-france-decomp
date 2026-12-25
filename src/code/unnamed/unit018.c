// unit018.c -- tables of the show: the contestants, their animations and the scripts of how they react, and the texts
//
// The debug info has this file's variables, but not its name: unit018 is its place in the link order. It has no functions.

#include "common.h"

// everyone who can stand on the stage. material is set when the picture is loaded
CONTESTANT_TYPE contestant[24] = {
    { NULL, "Angela", 41, "Local Government Officer", 0, "liz.hgo", "BANGELA.HGO" },
    { NULL, "Arthur", 66, "Retired Bank Manager", 0, "tom.hgo", "BANGELA.HGO" },
    { NULL, "Austin", 41, "Civil Servant", 0, "roger.hgo", "BAUSTIN.HGO" },
    { NULL, "Lorraine", 40, "PE teacher", 0, "nat.hgo", "BANGELA.HGO" },
    { NULL, "Eddie", 42, "Long Distance Haulier", 0, "scott.hgo", "BANGELA.HGO" },
    { NULL, "Jenny", 31, "Receptionist", 0, "nat.hgo", "BANGELA.HGO" },
    { NULL, "Tony", 39, "Recruitment Consultant", 0, "jas.hgo", "BTONY.HGO" },
    { NULL, "Samantha", 20, "Retail Manager", 0, "liz.hgo", "BANGELA.HGO" },
    { NULL, "Gary", 21, "Graduate", 0, "julian.hgo", "BGARY.HGO" },
    { NULL, "Jez", 16, "Student", 0, "tom.hgo", "BANGELA.HGO" },
    { NULL, "Karen", 25, "Secretary", 0, "liz.hgo", "BKAREN.HGO" },
    { NULL, "Kate", 22, "Medical Student", 0, "liz.hgo", "BANGELA.HGO" },
    { NULL, "Lucinda", 39, "Runs a Catering Business", 0, "liz.hgo", "BANGELA.HGO" },
    { NULL, "Maeve", 28, "Barmaid", 0, "liz.hgo", "BANGELA.HGO" },
    { NULL, "Barry", 38, "Cabbie", 0, "tom.hgo", "BANGELA.HGO" },
    { NULL, "Steve", 37, "Police Constable", 0, "roger.hgo", "BSTEVE.HGO" },
    { NULL, "Ravi", 24, "Trainee Accountant", 0, "tom.hgo", "BANGELA.HGO" },
    { NULL, "Rose", 59, "Housewife and Grandmother", 0, "jas.hgo", "BANGELA.HGO" },
    { NULL, "Ruth", 17, "Studying A levels", 0, "tom.hgo", "BANGELA.HGO" },
    { NULL, "Sarah", 47, "Journalist", 0, "nat.hgo", "BANGELA.HGO" },
    { NULL, "Nicholas", 45, "Commodities Trader", 0, "liz.hgo", "BNICH.HGO" },
    { NULL, "Sapphire", 38, "Interior Designer", 0, "tom.hgo", "BANGELA.HGO" },
    { NULL, "Tim", 29, "Computer Programmer", 0, "scott.hgo", "BANGELA.HGO" },
    { NULL, "William", 35, "Air Traffic Controller", 0, "julian.hgo", "BANGELA.HGO" }
};

// id is the entry's own index, which INIT checks. nu_pointer is set when the file is loaded
ANIMATION_TYPE character_anim[33] = {
    { 0, "104_100.ani", 100, NULL },
    { 1, "107_159.ani", 159, NULL },
    { 2, "108_178.ani", 178, NULL },
    { 3, "110_126.ani", 126, NULL },
    { 4, "113_66.ani", 66, NULL },
    { 5, "114_160.ani", 160, NULL },
    { 6, "115_144.ani", 144, NULL },
    { 7, "116_119.ani", 119, NULL },
    { 8, "119_165.ani", 165, NULL },
    { 9, "121_160.ani", 160, NULL },
    { 10, "122_100.ani", 100, NULL },
    { 11, "124_172.ani", 172, NULL },
    { 12, "129_65.ani", 65, NULL },
    { 13, "131_111.ani", 111, NULL },
    { 14, "137_50.ani", 50, NULL },
    { 15, "139_85.ani", 85, NULL },
    { 16, "141_67.ani", 67, NULL },
    { 17, "143_90.ani", 90, NULL },
    { 18, "146_102.ani", 102, NULL },
    { 19, "148_97.ani", 97, NULL },
    { 20, "150_64.ani", 64, NULL },
    { 21, "151_94.ani", 94, NULL },
    { 22, "154_185.ani", 185, NULL },
    { 23, "157_114.ani", 114, NULL },
    { 24, "159_86.ani", 86, NULL },
    { 25, "160_139.ani", 139, NULL },
    { 26, "163_115.ani", 115, NULL },
    { 27, "166_86.ani", 86, NULL },
    { 28, "167_135.ani", 135, NULL },
    { 29, "169_109.ani", 109, NULL },
    { 30, "171_87.ani", 87, NULL },
    { 31, "173_124.ani", 124, NULL },
    { 32, "175_109.ani", 109, NULL }
};

// Six scripts each, one per column: after a right answer, after a pass and after a wrong one. SCRIPT.c describes the numbers
short pos_script[11][6] = {
    { 6, 4, 3, 1, 1, 1 },
    { 148, 148, 148, 148, 148, 1310 },
    { 1350, 1310, 1310, 1330, 1310, 153 },
    { 14, 153, 153, 1370, 153, 1320 },
    { 1370, 14, 1320, 3, 3, 3 },
    { 137, 1350, 14, 153, 1330, 153 },
    { 128, 1370, 153, 128, 1370, 1330 },
    { 128, 137, 1350, 128, 153, 1370 },
    { 128, 128, 1370, 128, 128, 153 },
    { 128, 153, 128, 128, 128, 128 },
    { 128, 128, 128, 128, 128, 128 }
};

short pass_script[9][6] = {
    { 15, 3, 15, 15, 1, 20 },
    { 148, 148, 148, 148, 148, 148 },
    { 1290, 1310, 1300, 1310, 1310, 1310 },
    { 1380, 153, 1380, 15, 153, 153 },
    { 128, 15, 128, 153, 1320, 1320 },
    { 128, 1290, 128, 1300, 15, 15 },
    { 128, 1380, 128, 1380, 153, 153 },
    { 128, 128, 128, 128, 1290, 1300 },
    { 128, 128, 128, 128, 1380, 1380 }
};

short neg_script[11][6] = {
    { 3, 15, 5, 15, 3, 20 },
    { 148, 148, 148, 148, 148, 148 },
    { 1360, 1310, 1310, 15, 1310, 1310 },
    { 1370, 153, 153, 1340, 153, 153 },
    { 153, 15, 1320, 1370, 15, 1320 },
    { 128, 1360, 15, 153, 1340, 153 },
    { 128, 1370, 153, 128, 1370, 15 },
    { 128, 153, 1360, 128, 153, 1340 },
    { 128, 128, 1370, 128, 128, 1370 },
    { 128, 128, 153, 128, 128, 153 },
    { 128, 128, 128, 128, 128, 128 }
};

// the texts of the menus and of the show. The debug info has no names for the indices
char *game_text[] = {
    "Sélectionnez le candidat du", "mot de passe et entrez la", "suite de touches communiquée.", "Nom :",
    "Age :", "Solo", "Multijoueur", "Championnat", "Modifier les règles", "Normal", "Facile", "Junior", "Banque",
    "Tous les joueurs", "Joueurs humains uniquement", "Arts et divertissement", "Moins", "Normal", "Plus",
    "Histoire et littérature", "Stars et lieux célèbres", "Science et nature", "Sport et loisir",
    "Réponses de l'ordinateur", "Affichées", "Masquées", "Joueur humain", "Contrôlé par l'ordinateur",
    "Retirer", "Jeu complet avec 7 candidats", "Commencer la manche", " candidats",
    "Voici le mot de passe pour la", "2e manche du Championnat", "3e manche du Championnat",
    "4e manche du Championnat", "Pour utiliser le mot de passe, placez le curseur sur le",
    "joueur affiché ci-dessus et suivez les indications données.", "LE MAILLON FAIBLE", "SAISIR MOT DE PASSE",
    "1ère MANCHE DU CHAMPIONNAT", "2ème MANCHE DU CHAMPIONNAT", "3ème MANCHE DU CHAMPIONNAT",
    "4ème MANCHE DU CHAMPIONNAT", "CHOISISSEZ UN CANDIDAT", "CHOISISSEZ VOS CANDIDATS", "LES CANDIDATS",
    "MODIFIER LES REGLES", "CREDITS", "DIFFICULTE", "FELICITATIONS !", "Continuer Championnat",
    "Retour au menu principal", "Accepter", "Annuler", "Saisir mot de passe", "Annuler mot de passe",
    "Appuyez sur START pour jouer", "Insérez une manette dans le port de manette N°1",
    "FIN DU TEMPS REGLEMENTAIRE", "'BANQUE'", "MAXIMUM ATTEINT",
    "En tant que Maillon fort de la dernière manche, vous pouvez choisir",
    "de laisser ou de garder la main pour l'épreuve de la Mort subite.", "Vote en cours...",
    "A vous de désigner le Maillon Faible", "Vous êtes le maillon fort,", "à vous de décider.",
    "(Le Maillon fort) Je vote pour...", "(Le Maillon faible) Je vote pour...", "Je vote pour...", "'CORRECT'",
    "'FAUX'", "'PASSE'", "PAUSE", "Continuer", "Quitter", "Etes-vous sûr ?", "Oui", "Non", "Garder la main",
    "Laisser la main", "Je garde la main", "Je laisse la main", "MODE DEMO",
    "Insérez une manette dans le port de manette N°1", "pour ", "Insultes", "avec ", "¬€",
    "En tant que Maillon fort de la dernière Manche,", "vous pouvez choisir de laisser ou de garder la ",
    "main pour l'épreuve de la Mort subite.", "Pour utiliser ce mot de passe, vous vous",
    "placerez sur ce candidat et appuierez sur", "les touches ci-dessus."
};
