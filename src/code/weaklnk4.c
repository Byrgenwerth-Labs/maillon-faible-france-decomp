// weaklnk4.c -- the contestants: who they are, how they feel, answer, bank and vote, and who is the weakest
// and the strongest link

#include "common.h"

// How much the contestants like each other, 0 to 96. A row belongs to the one who is liked, a column to the one
// who likes, both in the order of contestant_fact. likes_each_person points to the top of a column
unsigned char liketable[576] = {
    48, 48, 72, 72, 72, 48, 72, 48, 72, 48, 72, 48, 24, 48, 72, 48, 48, 48, 48, 48, 24, 24, 48, 48,    // Josette
    48, 48, 72, 72, 72, 48, 48, 48, 72, 48, 72, 48, 48, 24, 72, 48, 48, 72, 48, 48, 24,  0, 48, 48,    // Carole
    48, 24, 48, 24, 48, 48, 48, 24, 24, 48, 48, 72, 24, 24, 48, 48, 24, 48, 48,  0, 48, 72, 24, 48,    // Robert
    48, 24, 24, 48, 24, 48, 24, 72, 48, 48, 48, 72, 48, 48, 24, 48, 72, 48, 72, 48, 48, 48, 72, 48,    // Bernard
    48, 72, 72, 24, 48, 48, 72, 24, 24, 48, 48, 72, 24, 72, 96, 48, 24, 48, 48,  0, 24, 72, 72, 48,    // Sébastien
    48, 72, 48, 72, 72, 48, 48, 48, 48, 48, 48, 72, 48, 72, 72, 48, 72, 48, 48, 48, 48, 72, 72, 48,    // Guillaume
    48, 48, 48, 24, 48, 48, 48, 24, 48, 48, 48, 48, 24, 24, 24, 48, 48, 48, 48, 48, 48, 48, 48, 48,    // Gérard
    48, 48, 72, 72, 72, 48, 48, 72, 72, 48, 72, 48, 48, 48, 48, 48, 48, 72, 48, 48, 72, 24, 48, 48,    // Marie
    48, 24, 48, 48, 48, 72, 48, 48, 48, 48, 48, 24, 24, 48, 72, 48, 48, 48, 72, 48, 72, 48, 48, 48,    // Patrick
    48, 24, 48, 48, 72, 48, 48, 48, 48, 48, 72, 48, 24, 48, 24, 48, 48, 48, 48, 48, 48, 24, 48, 48,    // Maggie
    48, 24, 24, 48, 24, 48, 48, 24, 48, 48, 48, 48, 24, 24, 24, 48, 72, 48, 48,  0, 48, 72, 72, 48,    // Cyril
    48, 48, 72, 96, 72, 48, 48, 72, 48, 48, 72, 48, 72, 24, 72, 48, 48, 96, 48, 48, 72, 24, 48, 48,    // Nicole
    48, 48, 24, 72, 48, 24, 48, 48, 48, 48, 48, 72, 48, 24, 72, 48, 48, 48, 72, 48, 48, 48, 72, 48,    // Gautier
    48, 48, 72, 96, 72, 72, 48, 72, 48, 48, 72, 72, 72, 48, 96, 48, 48, 72, 48, 48, 72,  0, 48, 48,    // Virginie
    48, 24, 72, 48, 72, 48, 24, 72, 72, 48, 72, 24, 48, 48, 48, 48,  0, 48, 48, 96, 48,  0, 48, 48,    // Diane
    48, 48, 48, 48, 72, 48, 48, 72, 48, 48, 72, 48, 48, 48, 48, 48, 48, 72, 48, 48, 48, 24, 48, 48,    // Nathalie
    48, 48, 24, 48, 48, 48, 48, 48, 24, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 24, 48, 72, 72, 48,    // François
    48, 48, 24, 72, 24, 48, 48, 72, 48, 48, 48, 48, 72, 24, 72, 48, 48, 48, 48, 48, 48, 72, 72, 48,    // Jean-Marc
    48, 24, 72, 24, 48, 48, 48, 48, 96, 48, 72, 24, 48, 48, 72, 48, 48, 48, 48, 48, 72, 48, 48, 48,    // Jocelyne
    48, 48, 48, 72, 24, 48, 48, 72, 48, 48, 72, 48, 72, 48, 48, 48, 48, 72, 48, 48, 48, 24, 48, 48,    // Emma
    48, 72, 72, 48, 72, 48, 72, 48, 72, 48, 72, 48, 24, 48, 96, 48, 24, 72, 72, 48, 48, 24, 48, 48,    // Brigitte
    48, 24, 96, 48, 96, 72, 48, 48,  0, 48, 72, 24, 24, 24, 72, 48, 72, 72, 48, 48, 24, 48, 48, 48,    // Caroline
    48, 24, 48, 24, 48, 48, 72, 48, 48, 48, 48, 48, 24, 24, 24, 48, 48, 72, 72, 48, 48, 48, 48, 48,    // Antoine
    48, 48, 24, 48, 24, 48, 48, 48, 48, 48, 48, 48, 24, 48, 48, 48, 72, 48, 48, 48, 48, 72, 72, 48     // William
};

// How many of a hundred questions a contestant gets right, for each category: leisure, science, arts, nature,
// literature, history, places, sport, people, entertainment, and the questions from the tables
unsigned char catcorrect[][11] = {
    { 70, 93, 70, 93, 50, 82, 70, 50, 70, 82, 70 },    // Josette
    { 82, 50, 93, 70, 50, 70, 82, 70, 82, 50, 50 },    // Carole
    { 50, 93, 70, 93, 70, 70, 82, 70, 82, 50, 70 },    // Robert
    { 82, 70, 82, 70, 50, 50, 70, 93, 70, 70, 70 },    // Bernard
    { 70, 50, 70, 70, 93, 82, 93, 50, 93, 82, 93 },    // Sébastien
    { 82, 70, 50, 70, 70, 82, 50, 93, 70, 82, 70 },    // Guillaume
    { 70, 50, 50, 70, 70, 93, 70, 82, 70, 70, 70 },    // Gérard
    { 70, 50, 82, 50, 50, 70, 93, 70, 93, 70, 50 },    // Marie
    { 50, 93, 70, 93, 70, 70, 82, 50, 82, 70, 70 },    // Patrick
    { 70, 50, 82, 70, 70, 70, 70, 93, 70, 50, 70 },    // Maggie
    { 70, 70, 50, 70, 50, 70, 93, 82, 93, 70, 70 },    // Cyril
    { 82, 70, 70, 70, 70, 82, 50, 93, 50, 82, 70 },    // Nicole
    { 82, 70, 82, 50, 50, 50, 70, 93, 70, 70, 50 },    // Gautier
    { 70, 93, 70, 93, 93, 82, 50, 70, 70, 82, 93 },    // Virginie
    { 82, 50, 93, 70, 70, 70, 82, 50, 82, 70, 70 },    // Diane
    { 82, 70, 93, 50, 70, 50, 70, 82, 70, 70, 70 },    // Nathalie
    { 70, 70, 50, 70, 50, 70, 93, 82, 93, 70, 70 },    // François
    { 82, 70, 82, 50, 70, 70, 70, 93, 50, 70, 70 },    // Jean-Marc
    { 70, 93, 82, 93, 70, 70, 70, 50, 70, 50, 70 },    // Jocelyne
    { 82, 50, 93, 70, 70, 70, 82, 50, 82, 70, 70 },    // Emma
    { 70, 70, 82, 70, 93, 50, 93, 70, 93, 70, 93 },    // Brigitte
    { 82, 70, 50, 70, 50, 70, 82, 93, 82, 70, 50 },    // Caroline
    { 50, 93, 70, 93, 93, 82, 70, 50, 70, 82, 93 },    // Antoine
    { 70, 93, 82, 93, 70, 70, 70, 70, 50, 50, 70 }     // William
};

// The lines of an entry are:
//   name, occupation, age, gender (1 for a woman), sort
//   EMOTION_...: the outward emotion and the self-worth at the start, and how much each of them varies
//   QUESTION_dithering, QUESTION_preferred_height_for_banking
//   hates_dithering, hates_banking_early, hates_losing_money, hates_questions_wrong, tendency_to_strategic_voting,
//   favour_people_in_close_proximity, takes_into_account_previous_round_form
//   likes_each_person, category_correct, player_type
//   the models: body, head with an open and with a closed mouth
//   the model of the name on the pod, the speech that introduces the contestant, the model of the written name,
//   the sound bank
//   group, alphabet_order, animation, status_of_animation, clock, order
contestant_fact_struct contestant_fact[] = {
    {
        "Josette", "Employée de mairie", 43, 1, 0,
        128, 128, 255, 255,
        64, 5,
        96, 16, 32, 192, 128, 0, 64,
        &liketable[0], catcorrect[0], 0,
        "hgo\\Body\\AngBody.hgo", "hgo\\OpenHead\\angOH.hgo", "hgo\\ClosHead\\angCH.hgo",
        "hgo\\FR_NAME\\BJOSET.HGO", "JOSETTE_INTRO", "hgo\\fr_scrwl\\scwljose.hgo", "JOSETTE",
        1, 15, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "Carole", "Secrétaire", 25, 1, 9,
        128, 128, 255, 255,
        255, 5,
        0, 16, 32, 192, 32, 96, 64,
        &liketable[1], catcorrect[1], 0,
        "hgo\\Body\\karbody.hgo", "hgo\\OpenHead\\karOH.hgo", "hgo\\ClosHead\\karCH.hgo",
        "hgo\\FR_NAME\\BCAROL.HGO", "CAROLE_INTRO", "hgo\\fr_scrwl\\scwlcaro.hgo", "CAROLE",
        1, 4, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "Robert", "Agent de sécurité", 45, 0, 20,
        128, 128, 255, 255,
        64, 5,
        96, 48, 32, 192, 32, 0, 128,
        &liketable[2], catcorrect[2], 0,
        "hgo\\Body\\nicBody.hgo", "hgo\\OpenHead\\nicOH.hgo", "hgo\\ClosHead\\nicCH.hgo",
        "hgo\\FR_NAME\\BROBER.HGO", "ROBERT_INTRO", "hgo\\fr_scrwl\\scwlrobe.hgo", "ROBERT",
        1, 21, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "Bernard", "Artiste peintre", 25, 0, 5,
        128, 128, 255, 255,
        64, 5,
        96, 16, 32, 255, 32, 0, 64,
        &liketable[3], catcorrect[3], 0,
        "hgo\\Body\\garbody.hgo", "hgo\\OpenHead\\garOH.hgo", "hgo\\ClosHead\\garCH.hgo",
        "hgo\\FR_NAME\\BBERNA.HGO", "BERNARD_INTRO", "hgo\\fr_scrwl\\scwlbern.hgo", "BERNARD",
        0, 2, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "Sébastien", "Trader", 37, 0, 14,
        160, 128, 255, 255,
        64, 8,
        96, 96, 32, 192, 128, 0, 64,
        &liketable[4], catcorrect[4], 0,
        "hgo\\Body\\stebody.hgo", "hgo\\OpenHead\\steOH.hgo", "hgo\\ClosHead\\steCH.hgo",
        "hgo\\FR_NAME\\BSEBAS.HGO", "SEBASTIEN_INTRO", "hgo\\fr_scrwl\\scwlseba.hgo", "SEBASTIEN",
        1, 22, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "Guillaume", "Négociant en vins", 39, 0, 22,
        160, 128, 255, 255,
        64, 8,
        96, 96, 32, 192, 128, 0, 64,
        &liketable[5], catcorrect[5], 0,
        "hgo\\Body\\tonbody.hgo", "hgo\\OpenHead\\tonOH.hgo", "hgo\\ClosHead\\tonCH.hgo",
        "hgo\\FR_NAME\\BGUILL.HGO", "GUILLAUME_INTRO", "hgo\\fr_scrwl\\scwlguil.hgo", "GUILLAUME",
        1, 12, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "Gérard", "Fonctionnaire", 41, 0, 2,
        128, 128, 255, 255,
        64, 5,
        96, 16, 32, 192, 32, 96, 64,
        &liketable[6], catcorrect[6], 0,
        "hgo\\Body\\ausbody.hgo", "hgo\\OpenHead\\ausOH.hgo", "hgo\\ClosHead\\ausCH.hgo",
        "hgo\\FR_NAME\\BGERAR.HGO", "GERARD_INTRO", "hgo\\fr_scrwl\\scwlgera.hgo", "GERARD",
        1, 11, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "Marie", "Réceptionniste", 31, 1, 6,
        128, 128, 255, 255,
        255, 5,
        0, 48, 32, 192, 32, 0, 64,
        &liketable[7], catcorrect[7], 0,
        "hgo\\Body\\jenbody.hgo", "hgo\\OpenHead\\jenOH.hgo", "hgo\\ClosHead\\jenCH.hgo",
        "hgo\\FR_NAME\\BMARIE.HGO", "MARIE_INTRO", "hgo\\fr_scrwl\\SCWLmari.hgo", "MARIE",
        1, 17, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "Patrick", "Propriétaire d'un gîte rural", 66, 0, 1,
        128, 128, 255, 255,
        64, 5,
        96, 16, 64, 192, 32, 96, 128,
        &liketable[8], catcorrect[8], 0,
        "hgo\\Body\\artbody.hgo", "hgo\\OpenHead\\artOH.hgo", "hgo\\ClosHead\\artCH.hgo",
        "hgo\\FR_NAME\\BPATRI.HGO", "PATRICK_INTRO", "hgo\\fr_scrwl\\SCWLpatr.hgo", "PATRICK",
        2, 20, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "Maggie", "Professeur de sport", 40, 1, 11,
        128, 128, 255, 255,
        64, 5,
        96, 16, 32, 192, 32, 0, 64,
        &liketable[9], catcorrect[9], 0,
        "hgo\\Body\\lorbody.hgo", "hgo\\OpenHead\\lorOH.hgo", "hgo\\ClosHead\\lorCH.hgo",
        "hgo\\FR_NAME\\BMAGGI.HGO", "MAGGIE_INTRO", "hgo\\fr_scrwl\\SCWLmagg.hgo", "MAGGIE",
        1, 16, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "Cyril", "Routier", 42, 0, 4,
        128, 128, 255, 255,
        255, 5,
        0, 46, 32, 192, 32, 0, 64,
        &liketable[10], catcorrect[10], 0,
        "hgo\\Body\\eddbody.hgo", "hgo\\OpenHead\\eddOH.hgo", "hgo\\ClosHead\\eddCH.hgo",
        "hgo\\FR_NAME\\BCYRIL.HGO", "CYRIL_INTRO", "hgo\\fr_scrwl\\SCWLcyri.hgo", "CYRIL",
        1, 6, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "Nicole", "Responsable de magasin", 36, 1, 17,
        160, 128, 255, 255,
        64, 5,
        96, 16, 64, 192, 32, 0, 64,
        &liketable[11], catcorrect[11], 0,
        "hgo\\Body\\lucbody.hgo", "hgo\\OpenHead\\lucOH.hgo", "hgo\\ClosHead\\lucCH.hgo",
        "hgo\\FR_NAME\\BNICOL.HGO", "NICOLE_INTRO", "hgo\\fr_scrwl\\scwlnico.hgo", "NICOLE",
        1, 19, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "Gautier", "DJ", 18, 0, 7,
        160, 128, 255, 255,
        255, 3,
        0, 0, 32, 192, 32, 0, 64,
        &liketable[12], catcorrect[12], 0,
        "hgo\\Body\\jezBody.hgo", "hgo\\OpenHead\\JezOH.hgo", "hgo\\ClosHead\\JezCH.hgo",
        "hgo\\FR_NAME\\BGAUTI.HGO", "GAUTIER_INTRO", "hgo\\fr_scrwl\\scwlgaut.hgo", "GAUTIER",
        0, 10, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "Virginie", "Etudiante en médecine", 22, 1, 10,
        128, 128, 255, 255,
        64, 5,
        96, 16, 32, 255, 128, 0, 64,
        &liketable[13], catcorrect[13], 0,
        "hgo\\Body\\samBody.hgo", "hgo\\OpenHead\\samOH.hgo", "hgo\\ClosHead\\samCH.hgo",
        "hgo\\FR_NAME\\BVIRGI.HGO", "VIRGINIE_INTRO", "hgo\\fr_scrwl\\scwlvirg.hgo", "VIRGINIE",
        0, 23, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "Diane", "Esthéticienne", 29, 1, 12,
        128, 128, 255, 255,
        64, 8,
        96, 96, 64, 192, 128, 0, 64,
        &liketable[14], catcorrect[14], 0,
        "hgo\\Body\\katBody.hgo", "hgo\\OpenHead\\katOH.hgo", "hgo\\ClosHead\\katCH.hgo",
        "hgo\\FR_NAME\\BDIANE.HGO", "DIANE_INTRO", "hgo\\fr_scrwl\\scwldian.hgo", "DIANE",
        1, 7, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "Nathalie", "Serveuse", 39, 1, 13,
        128, 128, 255, 255,
        64, 5,
        96, 48, 32, 192, 32, 0, 64,
        &liketable[15], catcorrect[15], 0,
        "hgo\\Body\\Sarbody.hgo", "hgo\\OpenHead\\sarOH.hgo", "hgo\\ClosHead\\sarCH.hgo",
        "hgo\\FR_NAME\\BNATHA.HGO", "NATHALIE_INTRO", "hgo\\fr_scrwl\\scwlnath.hgo", "NATHALIE",
        1, 18, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "François", "Moniteur de moto-école", 38, 0, 3,
        128, 128, 255, 255,
        64, 8,
        96, 96, 32, 192, 32, 96, 128,
        &liketable[16], catcorrect[16], 0,
        "hgo\\Body\\barbody.hgo", "hgo\\OpenHead\\barOH.hgo", "hgo\\ClosHead\\barCH.hgo",
        "hgo\\FR_NAME\\BFRANC.HGO", "FRANCOIS_INTRO", "hgo\\fr_scrwl\\scwlfran.hgo", "FRANCOIS",
        1, 9, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "Jean-Marc", "Commercial", 24, 0, 15,
        128, 128, 255, 255,
        64, 5,
        96, 16, 64, 192, 32, 0, 64,
        &liketable[17], catcorrect[17], 0,
        "hgo\\Body\\ravbody.hgo", "hgo\\OpenHead\\ravOH.hgo", "hgo\\ClosHead\\ravCH.hgo",
        "hgo\\FR_NAME\\BJEAN.HGO", "JEAN_MARC_INTRO", "hgo\\fr_scrwl\\scwljean.hgo", "JEAN_MARC",
        1, 13, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "Jocelyne", "Femme au foyer", 59, 1, 16,
        160, 128, 255, 255,
        255, 3,
        0, 0, 32, 192, 32, 96, 64,
        &liketable[18], catcorrect[18], 0,
        "hgo\\Body\\rosBody.hgo", "hgo\\OpenHead\\RosOH.hgo", "hgo\\ClosHead\\rosCH.hgo",
        "hgo\\FR_NAME\\BJOCEL.HGO", "JOCELYNE_INTRO", "hgo\\fr_scrwl\\scwljoce.hgo", "JOCELYNE",
        2, 14, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "Emma", "Etudiante en Art Dramatique", 30, 1, 8,
        160, 128, 255, 255,
        64, 3,
        96, 0, 32, 192, 32, 0, 64,
        &liketable[19], catcorrect[19], 0,
        "hgo\\Body\\sapbody.hgo", "hgo\\OpenHead\\sapOH.hgo", "hgo\\ClosHead\\sapCH.hgo",
        "hgo\\FR_NAME\\BEMMA.HGO", "EMMA_INTRO", "hgo\\fr_scrwl\\scwlemma.hgo", "EMMA",
        0, 8, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "Brigitte", "Journaliste", 26, 1, 19,
        128, 128, 255, 255,
        64, 5,
        96, 16, 32, 255, 32, 0, 64,
        &liketable[20], catcorrect[20], 0,
        "hgo\\Body\\julBody.hgo", "hgo\\OpenHead\\JulOH.hgo", "hgo\\ClosHead\\JulCH.hgo",
        "hgo\\FR_NAME\\BBRIGI.HGO", "BRIGITTE_INTRO", "hgo\\fr_scrwl\\scwlbrig.hgo", "BRIGITTE",
        1, 3, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "Caroline", "Architecte d'intérieur", 37, 1, 18,
        128, 128, 255, 255,
        64, 5,
        96, 16, 64, 192, 32, 0, 64,
        &liketable[21], catcorrect[21], 0,
        "hgo\\Body\\maebody.hgo", "hgo\\OpenHead\\maeOH.hgo", "hgo\\ClosHead\\maeCH.hgo",
        "hgo\\FR_NAME\\BCARAL.HGO", "CAROLINE_INTRO", "hgo\\fr_scrwl\\scwlcara.hgo", "CAROLINE",
        1, 5, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "Antoine", "Informaticien", 29, 0, 21,
        128, 128, 255, 255,
        64, 5,
        96, 48, 32, 255, 128, 0, 64,
        &liketable[22], catcorrect[22], 0,
        "hgo\\Body\\timBody.hgo", "hgo\\OpenHead\\timOH.hgo", "hgo\\ClosHead\\timCH.hgo",
        "hgo\\FR_NAME\\BANTIO.HGO", "ANTOINE_INTRO", "hgo\\fr_scrwl\\scwlanto.hgo", "ANTOINE",
        1, 1, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "William", "Contrôleur aérien", 35, 0, 23,
        128, 128, 255, 255,
        255, 5,
        0, 16, 32, 255, 32, 0, 64,
        &liketable[23], catcorrect[23], 0,
        "hgo\\Body\\wilbody.hgo", "hgo\\OpenHead\\wilOH.hgo", "hgo\\ClosHead\\wilCH.hgo",
        "hgo\\FR_NAME\\BWILLI.HGO", "WILLIAM_INTRO", "hgo\\fr_scrwl\\scwlwill.hgo", "WILLIAM",
        1, 24, 0, ANI_COMPLETE, 0, 990000
    },
    {
        "DUD", "Used as blank contestant", 35, 0, 23,
        128, 128, 128, 128,
        160, 3,
        128, 128, 128, 128, 128, 128, 128,
        &liketable[0], catcorrect[6], 0,
        "hgo\\Body\\angBody.hgo", "hgo\\OpenHead\\angOH.hgo", "hgo\\ClosHead\\angCH.hgo",
        "hgo\\FR_NAME\\BJOSET.HGO", "JOSETTE_INTRO", "hgo\\fr_scrwl\\scwljose.hgo", "JOSETTE",
        0, 100, 0, ANI_COMPLETE, 0, 990000
    }
};

newcontestant_struct newcontestant[7];
int bank_amounts[8];
int strongest_link;
int weakest_link;
int bankmost_link;
int bbc_link1;
int bbc_link2;

/*
================
random_choice

A random number from 0 to 255
================
*/
int random_choice(void)
{
    int v;

    v = (int) (NuRandFloat() * 256.0f);

    return v;
}

/*
================
init_contestants

Sets everything that is counted for the seven contestants back to 0 for a new game. Those who take part get
new feelings at random.
================
*/
void init_contestants(void)
{
    int con;
    int lp;

    for (con = 0; con < 7; con++) {
        newcontestant[con].votes = 0;
        newcontestant[con].time_taken = 0;
        newcontestant[con].questions_asked = 0;
        newcontestant[con].questions_wrong = 0;
        newcontestant[con].question_accuracy = 0;
        newcontestant[con].total_questions_asked = 0;
        newcontestant[con].total_questions_wrong = 0;
        newcontestant[con].total_question_accuracy = 0;
        newcontestant[con].amount_banked = 0;
        newcontestant[con].amount_lost = 0;
        newcontestant[con].rating = 0;
        newcontestant[con].times_banked = 0;
        newcontestant[con].total_bankheight = 0;
        newcontestant[con].total_bankheight_questionwrong = 0;
        newcontestant[con].insult = 0;
        newcontestant[con].voteable = 0;
        newcontestant[con].bbc_calc[0] = 0;
        newcontestant[con].bbc_calc[1] = 0;
        newcontestant[con].bbc_calc[2] = 0;
        newcontestant[con].bbc_calc[3] = 0;
        newcontestant[con].bbc_calc[4] = 0;
        newcontestant[con].category_flags = 0;

        if (newcontestant[con].fact->player_type) {
            newcontestant[con].fact->EMOTION_initial_perception_of_self_worth = random_choice();
            newcontestant[con].fact->EMOTION_initial_outward_emotion = random_choice();

            newcontestant[con].EMOTION_perception_of_self_worth =
                    newcontestant[con].fact->EMOTION_initial_perception_of_self_worth;
            newcontestant[con].EMOTION_outward_emotion = newcontestant[con].fact->EMOTION_initial_outward_emotion;
        }
        newcontestant[con].randomemotion = random_choice();
        newcontestant[con].VOTING_STATS_number_of_votes_received = 0;
        for (lp = 0; lp < 7; lp++) {
            newcontestant[con].VOTING_STATS_other_contestant_score[lp] = 0;
            newcontestant[con].VOTING_STATS_other_contestant_running_score[lp] = 0;
        }
    }
}

/*
================
refresh_contestants

Prepares the contestants who are still in the game for the next round: adds the round's questions to the
totals, clears what is counted for one round, and brings the feelings and the votes against others back
towards their normal values.
================
*/
void refresh_contestants(void)
{
    int con;
    int initial;
    int current;
    int lp;
    int qa;

    for (con = 0; con < 7; con++) {
        if (newcontestant[con].fact->player_type) {
            newcontestant[con].total_questions_asked += newcontestant[con].questions_asked;
            newcontestant[con].total_questions_wrong += newcontestant[con].questions_wrong;
            qa = newcontestant[con].total_questions_asked;
            if (qa == 0) {
                qa = 1;
            }
            newcontestant[con].total_question_accuracy =
                    (newcontestant[con].total_questions_asked - newcontestant[con].total_questions_wrong) * 100 / qa;

            newcontestant[con].votes = 0;
            newcontestant[con].time_taken = 0;
            newcontestant[con].questions_asked = 0;
            newcontestant[con].questions_wrong = 0;
            newcontestant[con].question_accuracy = 0;
            newcontestant[con].amount_banked = 0;
            newcontestant[con].amount_lost = 0;
            newcontestant[con].rating = 0;
            newcontestant[con].times_banked = 0;
            newcontestant[con].total_bankheight = 0;
            newcontestant[con].total_bankheight_questionwrong = 0;
            newcontestant[con].insult = 0;
            newcontestant[con].voteable = 0;
            newcontestant[con].bbc_calc[0] = 0;
            newcontestant[con].bbc_calc[1] = 0;
            newcontestant[con].bbc_calc[2] = 0;
            newcontestant[con].bbc_calc[3] = 0;
            newcontestant[con].bbc_calc[4] = 0;
            newcontestant[con].category_flags = 0;

            initial = newcontestant[con].fact->EMOTION_initial_outward_emotion;
            current = newcontestant[con].EMOTION_outward_emotion;
            newcontestant[con].EMOTION_outward_emotion = (initial * 3 + current) / 4;

            initial = newcontestant[con].fact->EMOTION_initial_perception_of_self_worth;
            current = newcontestant[con].EMOTION_perception_of_self_worth;
            newcontestant[con].EMOTION_perception_of_self_worth = (initial * 3 + current) / 4;

            newcontestant[con].VOTING_STATS_number_of_votes_received = 0;
            for (lp = 0; lp < 7; lp++) {
                newcontestant[con].VOTING_STATS_other_contestant_score[lp] = 0;
                current = newcontestant[con].VOTING_STATS_other_contestant_running_score[lp];
                newcontestant[con].VOTING_STATS_other_contestant_running_score[lp] = (current + 7 * 128) / 8;
            }
        }
    }
}

/*
================
calc_contestant_emotions

Works out the contestant's actual emotion and self-worth, 0 to 255, from the initial values and from how far
the current ones are from 128. How much that counts is up to the contestant's variability.
================
*/
void calc_contestant_emotions(int con)
{
    int emotion;
    int selfworth;
    int base_emotion;
    int base_selfworth;
    int var_emotion;
    int var_selfworth;
    int em;
    int sw;

    emotion = newcontestant[con].EMOTION_outward_emotion;
    selfworth = newcontestant[con].EMOTION_perception_of_self_worth;
    base_emotion = newcontestant[con].fact->EMOTION_initial_outward_emotion;
    base_selfworth = newcontestant[con].fact->EMOTION_initial_perception_of_self_worth;
    var_emotion = newcontestant[con].fact->EMOTION_variability_of_outward_emotion;
    var_selfworth = newcontestant[con].fact->EMOTION_variability_of_perception_of_self_worth;

    em = base_emotion + (emotion - 128) * var_emotion / 256;
    sw = base_selfworth + (selfworth - 128) * var_selfworth / 256;
    if (em < 0) {
        em = 0;
    }
    if (em > 255) {
        em = 255;
    }
    if (sw < 0) {
        sw = 0;
    }
    if (sw > 255) {
        sw = 255;
    }
    newcontestant[con].EMOTION_actual_outward_emotion = em;
    newcontestant[con].EMOTION_actual_perception_of_self_worth = sw;
}

/*
================
update_with_contestant_answer

Counts an answer and changes the contestant's feelings by it. answer is YIPEE_RIGHT, OH_ARSE_WRONG,
DUNNO_PASS, 3 when the contestant has banked, or 4 when the time has run out during the question.
current_bank_height counts from 1, current_time is what the round's clock still has, in frames.
================
*/
void update_with_contestant_answer(int con, int current_time, int current_bank_height, int answer)
{
    int qa;
    int question;
    int old_time;
    int question_category;
    int category_accuracy;
    int self_worth;
    int sw;
    int emotion;
    int em;
    int tmp;

    question = 0;
    self_worth = 0;
    em = 0;
    sw = 0;

    question_category = newcontestant[con].question_asked_category;
    category_accuracy = newcontestant[con].fact->category_correct[question_category];

    emotion = newcontestant[con].EMOTION_outward_emotion;
    self_worth = newcontestant[con].EMOTION_perception_of_self_worth;

    switch (answer) {
    case YIPEE_RIGHT:
    default:
        newcontestant[con].bbc_calc[0]++;
        newcontestant[con].bbc_calc[3] += bank_amounts[current_bank_height];

        if (category_accuracy > 90) {
            sw = 4;
            em = -4;
        } else if (category_accuracy > 75) {
            sw = 16;
            em = -8;
        } else {
            sw = 8;
            em = -8;
        }
        em = (current_bank_height + 1) * em / 4;
        sw = (current_bank_height + 1) * sw / 4;
        if (em) {
            if (emotion > 128) {
                emotion += em;
                if (emotion < 128) {
                    emotion = 128;
                }
            }
        }
        if (sw) {
            self_worth += sw;
        }

        question = 1;
        break;
    case 4:    // the time is over. A question that was asked less than 200 frames before the end doesn't count
        if (current_time == 0) {
            old_time = newcontestant[con].question_asked_time;
            if (old_time < 200) {
                break;
            }
        }
        // fall through
    case OH_ARSE_WRONG:
    case DUNNO_PASS:
        newcontestant[con].category_flags |= 1 << question_category;
        newcontestant[con].bbc_calc[1]++;
        newcontestant[con].bbc_calc[4] += bank_amounts[current_bank_height];
        newcontestant[con].questions_wrong++;

        newcontestant[con].total_bankheight_questionwrong += current_bank_height;

        if (current_bank_height >= 2) {
            newcontestant[con].amount_lost += bank_amounts[current_bank_height - 1];
        }

        if (category_accuracy > 90) {
            sw = -32;
            em = 32;
        } else if (category_accuracy > 75) {
            sw = -24;
            em = 24;
        } else {
            sw = -16;
            em = 16;
        }
        em = (current_bank_height + 1) * em / 4;
        sw = (current_bank_height + 1) * sw / 4;
        if (em) {
            emotion += em;
        }
        if (sw) {
            self_worth += sw;
        }
        question = 1;
        break;
    case 3:    // no answer: the contestant has banked
        if (current_bank_height > 0) {
            newcontestant[con].bbc_calc[2] += bank_amounts[current_bank_height - 1];
            newcontestant[con].amount_banked += bank_amounts[current_bank_height - 1];
        }
        break;
    }
    if (self_worth > 255) {
        self_worth = 255;
    }
    if (self_worth < 0) {
        self_worth = 0;
    }
    if (emotion > 255) {
        emotion = 255;
    }
    if (emotion < 0) {
        emotion = 0;
    }
    newcontestant[con].EMOTION_outward_emotion = emotion;
    newcontestant[con].EMOTION_perception_of_self_worth = self_worth;

    calc_contestant_emotions(con);

    if (question) {
        newcontestant[con].questions_asked++;
        old_time = newcontestant[con].question_asked_time;
        tmp = old_time - current_time;    // the clock runs backwards
        if (newcontestant[con].fact->player_type == 1) {
            tmp -= 100;
        }
        if (tmp < 0) {
            tmp = 0;
        }
        newcontestant[con].time_taken += tmp;
        qa = newcontestant[con].questions_asked;
        if (qa == 0) {
            qa = 1;
        }
        newcontestant[con].question_accuracy = (newcontestant[con].questions_asked - newcontestant[con].questions_wrong)
                * 100 / qa;
        newcontestant[con].time_avg = newcontestant[con].time_taken * 100 / qa / 50;
    }
}

/*
================
ask_human_question

Notes when a human contestant gets a question, and its category
================
*/
void ask_human_question(int player, int current_time, int category)
{
    newcontestant[player].question_asked_time = current_time;
    newcontestant[player].question_asked_category = category;
}

/*
================
select_computer_answer

Chooses the answer of a computer contestant: 0 for the right one, otherwise the number of a wrong one below
answers. It gets harder with the number of the question. *speechdelay gets the time that the question takes,
*confidence a random number of percent.
================
*/
int select_computer_answer(int player, int questnum, int answers, int category, int questionlength, int current_time,
        int *speechdelay, int *confidence)
{
    int tmp;
    int dif;
    int choice;
    int cpu_acc;
    int rn;

    tmp = random_choice();
    tmp = tmp * 100 / 256;

    dif = questnum / 8;
    if (dif > 26) {
        dif = 26;
    }
    tmp += dif;
    if (tmp > 100) {
        tmp = 100;
    }
    cpu_acc = newcontestant[player].fact->category_correct[category];

    // choice 0 is the right answer, the others are wrong ones
    if (tmp <= cpu_acc) {
        choice = 0;
    } else if (answers >= 3) {
        rn = random_choice();
        choice = rn % (answers - 1) + 1;
    } else {
        choice = 1;
    }

    tmp = random_choice();
    tmp = tmp * 100 / 256;
    *confidence = tmp;

    *speechdelay = questionlength * 50 / 192;

    newcontestant[player].question_asked_time = current_time;
    newcontestant[player].question_asked_category = category;

    return choice;
}

signed char bank_offset[] = { -2, -1, -1, 0, 0, 1, 1, 2 };

/*
================
computer_bank

Whether a computer contestant banks before the next question: 1 for yes. current_bank_height counts from 1,
time is what the round's clock still has, in frames. Below 500 the contestant always banks, and also when that
reaches the target.
================
*/
int computer_bank(int con, int time, int current_bank_height)
{
    int bnk;
    int cpu_bnk;
    int r;
    int currentbankamount;
    int currentamount;
    int maxamount;

    bnk = 0;
    if (current_bank_height >= 2) {
        currentbankamount = bank_amounts[0];
        currentamount = bank_amounts[current_bank_height - 1];
        maxamount = bank_amounts[7];

        cpu_bnk = newcontestant[con].fact->QUESTION_preferred_height_for_banking;
        r = random_choice();
        cpu_bnk += bank_offset[r & 7];
        if (cpu_bnk <= 0) {
            cpu_bnk = 1;
        }
        if (cpu_bnk > 8) {
            cpu_bnk = 8;
        }

        // when the preferred height is reached, or for somebody who is often wrong
        if (current_bank_height >= cpu_bnk
                || (newcontestant[con].questions_asked && newcontestant[con].question_accuracy < 50)) {
            bnk = 1;
        }
        if (maxamount <= currentbankamount + currentamount) {
            bnk = 1;
        }
        if (time < 500) {
            bnk = 1;
        }
    }

    if (bnk) {
        newcontestant[con].times_banked++;
        newcontestant[con].total_bankheight += current_bank_height;
    }

    return bnk;
}

/*
================
contestant_anger

Changes the contestant's outward emotion. The higher the self-worth, the more.
================
*/
void contestant_anger(int con, int anger)
{
    int emotion;
    int self_worth;

    emotion = newcontestant[con].EMOTION_outward_emotion;
    self_worth = newcontestant[con].EMOTION_actual_perception_of_self_worth;
    if (self_worth < 32) {
        self_worth = 32;
    }
    emotion += anger * self_worth / 128;
    if (emotion > 255) {
        emotion = 255;
    }
    if (emotion < 0) {
        emotion = 0;
    }
    newcontestant[con].EMOTION_outward_emotion = emotion;
}

/*
================
contestant_selfworth

Changes the contestant's actual self-worth
================
*/
void contestant_selfworth(int con, int self)
{
    int self_worth;

    self_worth = newcontestant[con].EMOTION_actual_perception_of_self_worth;
    self_worth += self;
    if (self_worth > 255) {
        self_worth = 255;
    }
    if (self_worth < 0) {
        self_worth = 0;
    }
    newcontestant[con].EMOTION_actual_perception_of_self_worth = self_worth;
}

/*
================
calc_vote_emotions

What a vote does to the one it was for. The strongest link gets angry, everybody else mostly loses self-worth.
person isn't used.
================
*/
void calc_vote_emotions(int voted_for, int person)
{
    if (voted_for == strongest_link) {
        contestant_anger(voted_for, 32);
    } else {
        contestant_anger(voted_for, 8);
        contestant_selfworth(voted_for, -8);
    }

    calc_contestant_emotions(voted_for);
}

/*
================
select_contestant_to_vote

Chooses whom a computer contestant votes for, notes it in voted_for and returns it. Everyone who can be voted
for gets a rating from what the contestant hates and likes, and the highest one gets the vote.
================
*/
int select_contestant_to_vote(int con, int gameround)
{
    int max;
    int lp;
    int vote;
    int rating;
    int bias;
    int val;
    int tmp;

    max = -5000000;
    vote = 0;
    bias = 0;

    // how the contestant feels about the own part in the round
    if (con == strongest_link) {
        contestant_selfworth(con, 48);
        contestant_anger(con, -32);
    }
    if (con == bankmost_link) {
        contestant_selfworth(con, 24);
        contestant_anger(con, -32);
    }
    if (con == weakest_link) {
        contestant_selfworth(con, -32);
        contestant_anger(con, 32);
    }

    for (lp = 0; lp < 7; lp++) {
        if (newcontestant[lp].voteable) {
            rating = 0;

            // banking too early
            val = newcontestant[lp].times_banked;
            if (val) {
                val = newcontestant[lp].total_bankheight / val;
                if (val < 3) {
                    rating += newcontestant[con].fact->hates_banking_early;
                }
            }

            // slow answers
            val = newcontestant[lp].time_avg;
            if (val > (qgame_setting + 1) * 550) {
                rating += newcontestant[con].fact->hates_dithering;
            }
            if (val > (qgame_setting + 1) * 700) {
                rating += (val - (qgame_setting + 1) * 700) / 4;
            }

            // lost money, but nothing comes of it: the next value overwrites this one
            val = newcontestant[lp].total_bankheight_questionwrong - newcontestant[lp].total_bankheight;
            val *= newcontestant[con].fact->hates_losing_money;
            if (val < -384) {
                val = -384;
            }
            if (val > 384) {
                val = 384;
            }

            // wrong answers. One of them is sometimes forgotten
            tmp = newcontestant[lp].questions_wrong;
            if (tmp >= 2 && random_choice() < 80) {
                tmp--;
            }
            rating += newcontestant[con].fact->hates_questions_wrong * tmp;

            // the rounds before
            if (newcontestant[lp].total_questions_asked) {
                val = newcontestant[lp].total_question_accuracy;
                if (val < 50) {
                    rating += newcontestant[con].fact->takes_into_account_previous_round_form;
                }
                if (val > 75) {
                    rating -= newcontestant[con].fact->takes_into_account_previous_round_form;
                }
            }

            // the neighbours on both sides
            val = abs(con - lp);
            if (val == 1 || val == 2) {
                rating -= newcontestant[con].fact->favour_people_in_close_proximity / val;
            }

            // later in the game, voting against the strongest link
            if (lp == strongest_link && gameround >= 3) {
                switch (gameround) {
                default:
                    val = 0;
                    break;
                case 3:
                    val = newcontestant[con].fact->tendency_to_strategic_voting / 2;
                    break;
                case 4:
                    val = newcontestant[con].fact->tendency_to_strategic_voting;
                    break;
                case 5:
                    val = newcontestant[con].fact->tendency_to_strategic_voting + 96;
                    break;
                }
                tmp = random_choice();
                if (tmp < val) {
                    rating += 392;
                }
            }

            rating -= newcontestant[con].fact->likes_each_person[newcontestant[lp].index * 24];

            if (rating > max) {
                max = rating;
                vote = lp;
            }
        }
    }
    newcontestant[con].voted_for = vote;
    return vote;
}

/*
================
calc_bbc

One step in finding a link. Of the contestants still in question (bbc_flags), only those with the highest
value (pos 1) or the lowest one (pos 2) of bbc_calc[stage] stay. bbc_link1 gets the first of them, bbc_link2
the last. Returns how many there are. With stage -1 everyone who is in the game is in question again.

The stages are: 0 right answers, 1 wrong answers, 2 money banked, 3 money reached with right answers, 4 money
lost.
================
*/
int calc_bbc(int stage, int pos)
{
    int lp;
    int bit;
    int num;
    int highest;
    int lowest;
    int val;

    highest = -2000000000;
    lowest = 2000000000;
    if (stage == -1) {
        for (lp = 0; lp < 7; lp++) {
            if (newcontestant[lp].fact->player_type) {
                newcontestant[lp].bbc_flags = 1;
            } else {
                newcontestant[lp].bbc_flags = 0;
            }
        }
        return 0;
    }
    bit = 1 << stage;    // not used
    for (lp = 0; lp < 7; lp++) {
        if (newcontestant[lp].bbc_flags) {
            if (newcontestant[lp].bbc_calc[stage] > highest) {
                highest = newcontestant[lp].bbc_calc[stage];
            }
            if (newcontestant[lp].bbc_calc[stage] < lowest) {
                lowest = newcontestant[lp].bbc_calc[stage];
            }
        }
    }

    if (pos == 1) {
        val = highest;
    } else {
        val = lowest;
    }
    num = 0;
    bbc_link1 = -1;
    bbc_link2 = -1;
    for (lp = 0; lp < 7; lp++) {
        if (newcontestant[lp].bbc_flags) {
            if (newcontestant[lp].bbc_calc[stage] == val) {
                if (num) {
                    bbc_link2 = lp;
                } else {
                    bbc_link1 = lp;
                }
                num++;
            } else {
                newcontestant[lp].bbc_flags = 0;
            }
        }
    }
    if (bbc_link2 == -1) {
        bbc_link2 = bbc_link1;
    }
    return num;
}

/*
================
calc_bankmost_link

Returns who has banked the most
================
*/
int calc_bankmost_link(void)
{
    int tmp;

    calc_bbc(-1, 0);
    tmp = calc_bbc(2, 1);
    return bbc_link1;
}

/*
================
calc_weakest_link

Returns who has the most wrong answers. The fewest right ones, the least money banked, the most lost and the
least reached decide among equals. ignore is left out: the strongest link.
================
*/
int calc_weakest_link(int ignore)
{
    int tmp;

    calc_bbc(-1, 0);
    newcontestant[ignore].bbc_flags = 0;

    tmp = calc_bbc(1, 1);
    if (tmp >= 2) {
        tmp = calc_bbc(0, 2);
    }
    if (tmp >= 2) {
        tmp = calc_bbc(2, 2);
    }
    if (tmp >= 2) {
        tmp = calc_bbc(4, 1);
    }
    if (tmp >= 2) {
        tmp = calc_bbc(3, 2);
    }
    return bbc_link2;
}

/*
================
calc_strongest_link

Returns who has the most right answers. The fewest wrong ones, the most money banked, the most reached and the
least lost decide among equals.
================
*/
int calc_strongest_link(void)
{
    int tmp;

    calc_bbc(-1, 0);
    tmp = calc_bbc(0, 1);
    if (tmp >= 2) {
        tmp = calc_bbc(1, 2);
    }
    if (tmp >= 2) {
        tmp = calc_bbc(2, 1);
    }
    if (tmp >= 2) {
        tmp = calc_bbc(3, 1);
    }
    if (tmp >= 2) {
        tmp = calc_bbc(4, 2);
    }
    return bbc_link1;
}

/*
================
calc_bbc_links

Finds the round's bankmost_link, strongest_link and weakest_link
================
*/
void calc_bbc_links(void)
{
    bankmost_link = calc_bankmost_link();
    strongest_link = calc_strongest_link();
    weakest_link = calc_weakest_link(strongest_link);
}
