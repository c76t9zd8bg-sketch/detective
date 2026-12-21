#include "Story.h"
using namespace std;

Case* createPitonCup() {
    Case* c = new Case("The Missing Piton Cup",
        "The rain washes away footprints, but not the truth.\n\n"
        "In Soufriere, under the two Pitons, a beach resort is ready for its volleyball final "
        "at sunrise. Between 8 and 9 p.m. the lights went out, heavy rain started, and the "
        "Piton Cup vanished. A note was left in the empty case: 'The winner was decided tonight.' "
        "You have 12 hours.");

    // Clues found by searching
    Clue* kneePad = c->addClue(new PhysicalClue("kneepad", "Knee pad on the court",
        "A soaked knee pad by the net with Nadia's team number on the strap.", false, "Nadia"));
    Clue* caseNote = c->addClue(new PhysicalClue("casenote", "Note in the empty case",
        "'The winner was decided tonight.' It sounds like a player wrote it.", false, "Nadia"));
    Clue* trainingSheet = c->addClue(new PhysicalClue("trainingsheet", "Marcus's training sheet",
        "Marcus's handwritten training plan. The writing loops exactly like the note in the case.", true, "Marcus"));
    Clue* ribbon = c->addClue(new PhysicalClue("ribbon", "Gold ribbon",
        "Gold ribbon in Marcus's kit bag. It matches the ribbon tied to the Piton Cup.", true, "Marcus"));
    Clue* payNote = c->addClue(new PhysicalClue("paynote", "'Pay by Friday' note",
        "A crumpled note in Marcus's bag: 'You owe 2,000 dollars. Pay by Friday.'", false, "Marcus"));
    Clue* photo = c->addClue(new PhysicalClue("photo", "Kelvin's lightning photo",
        "A storm photo taken at 8:40 p.m. In the flash of lightning, Marcus is standing by the equipment shed.",
        true, "Marcus"));

    // Things suspects tell you
    Clue* nadiaSaid = c->addClue(new Testimony("nadia_said", "Nadia's confession", "Nadia",
        "Fine, I stayed. My knee is hurt so I practised alone. When the lights went out I heard someone run to the shed."));
    Clue* kelvinSaid = c->addClue(new Testimony("kelvin_said", "Kelvin's statement", "Kelvin",
        "I was shooting the storm from 8 till 9. I printed some at my booth but haven't looked at them properly."));
    Clue* roseSaw = c->addClue(new Testimony("rose_saw", "Auntie Rose's sighting", "Auntie Rose",
        "At quarter to nine a man in a team jacket ran past my stall with a heavy bag, heading to the shed."));

    Location court("The Beach Court", "The volleyball court on the sand, with the net already up.");
    court.hideClue(kneePad);
    Location clubhouse("The Clubhouse", "A wooden clubhouse with the empty trophy case by the door.");
    clubhouse.hideClue(caseNote);
    Location office("The Coaches' Office", "A small office full of kit bags and whiteboards.");
    office.hideClue(trainingSheet);
    office.hideClue(ribbon);
    office.hideClue(payNote);
    Location booth("Kelvin's Photo Booth", "A booth on the boardwalk where Kelvin prints his photos.");
    booth.hideClue(photo);

    c->addLocation(court);
    c->addLocation(clubhouse);
    c->addLocation(office);
    c->addLocation(booth);

    Suspect nadia("Nadia", "rival captain", "She keeps shifting her weight off one knee.",
        "I left after the team meeting at seven.", nadiaSaid);
    nadia.addReaction("kneepad", "Okay, it's mine. I came back to practise. I didn't want anyone to know about my knee.");
    nadia.addReaction("casenote", "Why would I write that? I want to win it on the court.");

    Suspect marcus("Marcus", "assistant coach", "Friendly, but he keeps checking his phone.",
        "I left at half seven, before the storm.");
    marcus.addReaction("photo", "That could be anyone in that rain!");
    marcus.addReaction("ribbon", "I must have picked it up at the rehearsal.");
    marcus.addReaction("paynote", "That's private.");
    marcus.addReaction("trainingsheet", "Lots of people write like that.");

    Suspect pierre("Mr. Pierre", "resort manager", "Sweating, and not just from the heat.",
        "I was in the clubhouse doing paperwork. I never insured the cup, so if it's gone, I'm finished.");
    pierre.addReaction("casenote", "That note was in the case. It sounds like a player's threat.");

    Suspect kelvin("Kelvin", "photographer", "Wet camera bag over his shoulder.",
        "I was on the boardwalk taking photos of the lightning.", kelvinSaid);
    kelvin.addReaction("photo", "I didn't even see him there! That's Marcus by the shed.");

    Suspect rose("Auntie Rose", "bakes and cocoa tea seller", "Warm and sharp-eyed.",
        "At my stall all night, keeping the cocoa tea hot.", roseSaw);
    rose.addReaction("photo", "That's the jacket! That's the man I saw.");

    c->addSuspect(nadia);
    c->addSuspect(marcus);
    c->addSuspect(pierre);
    c->addSuspect(kelvin);
    c->addSuspect(rose);

    c->setSolution(1,
        "Marcus never left. He cut the lights, took the Piton Cup to pay his debt, and left a note "
        "to blame Nadia. But the handwriting matched his training sheet, and Kelvin's photo caught "
        "him by the shed at 8:40.\n\nThe cup is found under the spare nets. The rain stops, the net "
        "goes up, and the game begins.");
    return c;
}
