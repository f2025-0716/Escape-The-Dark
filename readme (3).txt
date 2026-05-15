=========================================
  Game Name : Escape the Dark
  Course    : Object Oriented Programming (CSC-213)
  Instructor: Huda Sarfraz
  Student   : Nosheen Ayoub
  Roll No   : F2025-0716
=========================================

PURPOSE OF FILE
---------------
main.cpp
  Contains the complete Escape the Dark game in a single file.
  You wake up locked inside Blackwood Mansion at 3:00 AM.
  Every room has a ghost blocking the exit. Solve their
  riddle to pass. Fail too many times and your sanity
  drains away forever. Escape all 5 rooms to WIN!

  The file contains the following classes:

  Game (Base Class)
    - Abstract base class provided by the instructor
    - Contains pure virtual function play()
    - All game classes must inherit from this

  SanityMeter (Composition Class)
    - Tracks player sanity from 0 to 100
    - Drains when player gives a wrong answer
    - Restores slightly when player solves a riddle
    - Displays ASCII sanity bar e.g. [######....] 60%
    - Sanity hits 0 = player lost in darkness forever

  Ghost (Composition Class)
    - Each ghost has its own name, riddle, answer and taunt
    - Array of 5 Ghost objects used in the game
    - checkAnswer() converts input to lowercase for comparison
    - Demonstrates array of objects OOP concept
    - Each ghost has a unique scary personality

  EscapeTheDark (Derived Class)
    - Inherits from Game base class
    - Overrides play() function (Polymorphism)
    - Contains SanityMeter and Ghost array (Composition)
    - Ghost room order is shuffled randomly every playthrough
    - Hint system costs sanity points
    - Saves high score to escape_scores.txt (File Handling)

HOW TO COMPILE
--------------
  g++ main.cpp -o EscapeTheDark

HOW TO RUN
----------
  Windows : EscapeTheDark.exe
  Linux   : ./EscapeTheDark

HOW TO PLAY
-----------
  - You are trapped inside Blackwood Mansion
  - Each of the 5 rooms has a ghost blocking your exit
  - Read the ghost riddle carefully and type your answer
  - Correct answer = ghost vanishes, you move forward
  - Wrong answer   = sanity drains, ghost taunts you
  - 3 wrong answers per room = ghost wins that room
  - Type HINT for a clue (costs 20 sanity points)
  - Sanity hits 0  = Game Over, trapped forever
  - Escape all 5 rooms = YOU WIN!

  The 5 Ghosts:
  Room 1 - The Weeping Lady
  Room 2 - The Hollow Knight
  Room 3 - The Shadow Child
  Room 4 - The Burning Widow
  Room 5 - The Mansion Master

OOP CONCEPTS DEMONSTRATED
--------------------------
  Concept          Where Used
  -------          ----------
  Inheritance    : EscapeTheDark derives from Game base class
  Polymorphism   : play() is called via Game* pointer in main()
  Composition    : SanityMeter + Ghost objects inside EscapeTheDark
  Array of Objects: Ghost ghosts[5] — 5 ghost objects in array
  Encapsulation  : All private data with public interface only
  Abstraction    : Pure virtual play() in Game hides complexity
  File Handling  : High score saved to escape_scores.txt

CLO COVERAGE
------------
  CLO1 : Demonstrates understanding of OOP benefits through
         clean ghost and sanity class design
  CLO2 : Designed OOP solution with multiple interacting objects
         (Game, SanityMeter, Ghost, EscapeTheDark)
  CLO3 : Implemented, tested and debugged in C++ with proper
         use of inheritance, polymorphism and file handling

AI DISCLOSURE
-------------
  Game concept and class structure designed with assistance
  from Claude AI (claude.ai). All code was reviewed,
  understood and can be defended by the student.

=========================================