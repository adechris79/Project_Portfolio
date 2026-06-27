# File:         proj2.py
# Author:       Michael Neary
# Implementor:  Christopher Adewole
# Date:         18 April 2018
# Description:
#           A simplified game of battleship with hardcoded ship locations

###########################################################
#    Name:   printBoard(attacks)
#    Desc:   prints board including updated tile values
#  Inputs:   attacks; an updatable array (2D list) of
#            tile values
# Outputs:   none; this is a print function
def printBoard(attacks):

    # just prints column labels
    print("    ",end="") # initial space before column number
    for i in range(9):
        print(i,end="   ")
    print("9")

    # prints basically everything else minus the dashes
    for i in range(10):
        print("  ",end="") # spaces dashes to start after row numbers' column
        for j in range(20): # prints dashes to the length of the board
            print("-",end="-")
        print("-") # ends line of dashes
        print(i,end=" ")
        for j in range(10):
            print("|",end=" " + attacks[i][j] + " ")
            # attack is a 2D list containing empty
            # characters, Xs, and Os dep on attack
            # results
        print("|")

    # this block prints the last line of dashes
    print("  ",end="")
    for j in range(20):
        print("-",end="-")
    print("-")
    print("")

###########################################################
#    Name:   createArray()
#    Desc:   creates a 2D array mapping the board that can
#            be assigned to any list variable
#  Inputs:   none; simply creates an assignable 2D list
# Outputs:   mapItem; an assignable 2D array (list)
#            mapping the board
def createArray():
    # this function creates a blank 2D array mapping the board
    mapItem = []

    for i in range(10): # indexes rows
        mapItem.append([])
        for j in range(10): # indexes columns
            mapItem[i].append(" ")

    return mapItem

###########################################################
#    Name:   hitLocations(hitList, shipList)
#    Desc:   defines locations of ships and assigns
#            letters to them
#  Inputs:   hitList; a 2D list mapping ship coordinates
#            (Xs) on the board
#            shipList; separate 2D list assigning specific
#            letters to these Xs
# Outputs:   none; updates shallow copies of inputs
def hitLocations(hitList, shipList):
    # aircraft carrier
    for i in range(2,7):
        hitList[i][7] = "X"
        shipList[i][7] = "A"

    # battleship
    for i in range(4):
        hitList[2][i] = "X"
        shipList[2][i] = "B"

    # cruiser
    for i in range(3,5):
        hitList[0][i] = "X"
        shipList[0][i] = "C"

    # destroyer
    for i in range(5,8):
        hitList[9][i] = "X"
        shipList[9][i] = "D"

    # submarine
    for i in range(5,8):
        hitList[i][4] = "X"
        shipList[i][4] = "S"

###########################################################
#    Name:   validInput(message)
#    Desc:   ensures that integer input is positive and
#            less than 10 (board dimensions)
#  Inputs:   message; an integer denoting either the
#            intended row or column values
# Outputs:   message; validated input
def validInput(message):

    while message < 0 or message > 9:
            
        if message < 0:
            message = int(input("Please enter positive value: "))
        elif message > 9:
            message = int(input("Please enter value less than 9: "))

    return message

###########################################################
#    Name:   hitCheck(row, col, hitList, attacks, cleanHits)
#    Desc:   updates value of attacks[row][col] to "X" if
#            row and col match respective hit coordinates
#            in hitList
#  Inputs:   row; an integer denoting the row number
#            col; an integer denoting the column number
#            hitList; a 2D list mapping ship coordinates
#            (Xs) on the board
#            attacks; an updatable array (2D list) of
#            tile values
#            cleanHits; stores tiles corresponding to
#            successful attacks in a 2D map (list)
#            of the board
# Outputs:   none; updates shallow copies of inputs
def hitCheck(row, col, hitList, attacks, cleanHits):

    # checks for hit
    if hitList[row][col] != attacks[row][col]:
        attacks[row][col] = hitList[row][col]
        cleanHits[row][col] = hitList[row][col]

    # changes coordinate value in attacks to O if miss
    else:
        attacks[row][col] = "O"

###########################################################
#    Name:   validHit(used, row, col)
#    Desc:   rejects attempts to repeat already-used
#            coordinates
#  Inputs:   used; a 2D list that stores player-attempted
#            coordinates
#            row; an integer denoting the row number
#            col; an integer denoting the column number
#            torpedoes; an integer donating the number of
#            attacks remaining
#            attacks; an updatable array (2D list) of
#            tile values
# Outputs:   coordinates; a 2-item list of unused,
#            validated coordinates
def validHit(used, row, col, torpedoes, attacks, hitList):

    coordinates = [row,col]

    while coordinates in used and torpedoes[0] > 1:

        torpedoes[0] -= 1

        print("")
        print("\t","Coordinates already used")
        print("")

        printBoard(attacks)

        print("Torpedoes remaining:", torpedoes[0])
        #validate row
        row = int(input("Enter new row:" + "\t" + "\t"))
        message = row
        row = validInput(message)
        #validate column
        col = int(input("Enter new column: " + "\t"))
        message = col
        col = validInput(message)
        # update condition
        coordinates = [row,col]

    # coordinates have now been used
    if torpedoes[0] > 1:
        used.append(coordinates)

    if torpedoes[0] == 1:
        torpedoes[0] -= 1
        hitCheck(row, col, hitList, attacks, cleanHits)

    return coordinates

###########################################################
#    Name:   sinkCheck(hitList, attacks, alreadySunk)
#    Desc:   checks for completely sunken ships
#  Inputs:   hitList; a 2D list mapping ship coordinates
#            (Xs) on the board
#            attacks; an updatable array (2D list) of
#            tile values
#            alreadySunk; a list of booleans denoting the
#            status of each ship
# Outputs:   none; updates and/or checks shallow copies
#            of inputs
def sinkCheck(hitList, attacks, alreadySunk):

    # aircraft carrier
    if alreadySunk[0] == False:
        carrier = []
        for i in range(2,7):
            carrier.append(attacks[i][7])
            if hitList[i][7] == attacks[i][7]:
                alreadySunk[0] = True
            else:
                alreadySunk[0] = False
            if " " in carrier:
                alreadySunk[0] = False

    # battleship
    if alreadySunk[1] == False:
        battleship = []
        for i in range(4):
            battleship.append(attacks[2][i])
            if hitList[2][i] == attacks[2][i]:
                alreadySunk[1] = True
            else:
                alreadySunk[1] = False
            if " " in battleship:
                alreadySunk[1] = False

    # cruiser
    if alreadySunk[2] == False:
        cruiser = []
        for i in range(3,5):
            cruiser.append(attacks[0][i])
            if hitList[0][i] == attacks[0][i]:
                alreadySunk[2] = True
            else:
                alreadySunk[2] = False
            if " " in cruiser:
                alreadySunk[2] = False

    # destroyer
    if alreadySunk[3] == False:
        destroyer = []
        for i in range(5,8):
            destroyer.append(attacks[9][i])
            if hitList[9][i] == attacks[9][i]:
                alreadySunk[3] = True
            else:
                alreadySunk[3] = False
            if " " in destroyer:
                alreadySunk[3] = False

    # submarine
    if alreadySunk[4] == False:
        submarine = []
        for i in range(5,8):
            submarine.append(attacks[i][4])
            if hitList[i][4] == attacks[i][4]:
                alreadySunk[4] = True
            else:
                alreadySunk[4] = False
            if " " in submarine:
                alreadySunk[4] = False

###########################################################
#    Name:   printSunk(alreadySunk)
#    Desc:   checks for sunken ships, prints ship type
#            sunk when found, and updates respective
#            boolean in alreadySunk to prevent further
#            checks
#  Inputs:   alreadySunk; a list of booleans denoting the
#            status of each ship
# Outputs:   none; print function
def printSunk(alreadySunk):

    shipType = ["Aircraft Carrier","Battleship","Cruiser","Destroyer","Submarine"]

    for i in range(len(alreadySunk)):
        if alreadySunk[i] == True:
            print("")
            print("\t","You sunk the",shipType[i],end="!")
            print("")
            alreadySunk[i] = "Don't repeatedly print"
            # Will print at every call if value is not updated

###########################################################
#    Name:   results(attacks, hitList, shipList, cleanHits)
#    Desc:   remaps attacks to include ships that were
#            missed, denoted  by letters from shipList,
#            by comparing successful hits from cleanHits
#            to ship locations from hitList
#  Inputs:   hitList; a 2D list mapping ship coordinates
#            (Xs) on the board
#            attacks; an updatable array (2D list) of
#            tile values
#            shipList; separate 2D list assigning specific
#            letters to these Xs
#            cleanHits; stores tiles corresponding to
#            successful attacks in a 2D map (list)
#            of the board
# Outputs:   attacks; board map updated to include missed
#            ships
def results(attacks, hitList, shipList, cleanHits):

    for i in range(len(attacks)):
        for j in range(len(attacks[i])):
            if hitList[i][j] != cleanHits[i][j]:
                attacks[i][j] = shipList[i][j]

    return attacks

###########################################################
#    Name:  playAgain()
#    Desc:  restarts function if user wants to play again
#  Inputs:  none
# Outputs:  none
def playAgain():
    
    again = input("\t" + " Play again? (Y/N): ")

    print("")

    while again != "Y" and again != "N":
        print("Please answer [Y] or [N]")
        again = input("Play again? ")
        print("")

    if again == "Y":
        main()
    elif again == "N":
        print("Thanks for playing!")
        print("",end="\n")
            
def main():

    used = [[-1,-1]] # a list of used coordinates containing a set of dummy coordinates

    torpedoes = [5]

    # this block creates arrays tracking attacks, hit locations,
    # and successful hits respectively; initially blank
    attacks = createArray() # active map of the board
    hitList = createArray() # inactive map of ship locations
    shipList = createArray() # lettered version of hitList
    cleanHits = createArray() # maps successful hits from user input

    # a list of flags that denote the respective sunken status of each ship
    alreadySunk = [False,False,False,False,False]

    # defines ship locations in hitList
    hitLocations(hitList, shipList)

    # initially prints empty board
    printBoard(attacks)

    while torpedoes[0] > 0 and hitList != cleanHits:

        print("Torpedoes remaining:",torpedoes[0])

        # takes user input for row and validates
        row = int(input("Enter row number:" + "\t"))
        message = row
        row = validInput(message)

        # takes user input for column and validates
        col = int(input("Enter column number:" + "\t"))
        message = col
        col = validInput(message)

        # ensures hit has not been used
        coordinates = validHit(used, row, col, torpedoes, attacks, hitList)
        row = coordinates[0]
        col = coordinates[1]

        # checks for successful hits, sinks, and updates alreadySunk
        # flags respectively
        if torpedoes[0] > 0 and coordinates in used:
            hitCheck(row, col, hitList, attacks, cleanHits)
            sinkCheck(hitList, attacks, alreadySunk)
            printSunk(alreadySunk)
        
        torpedoes[0] -= 1
        print("")

        # if out of torpedoes, exit while loop and update attacks
        # before printing
        if torpedoes[0] > 0:
            printBoard(attacks)

    if torpedoes[0] <= 0:
        # updates attacks to include parts of ships that were missed
        attacks = results(attacks, hitList, shipList, cleanHits)
        print("")
        print("\t","Game over")
        print("")
        print("Here are the coordinates you missed:")
        print("")
        printBoard(attacks)

    else:
        printBoard(attacks)
        print("")
        print("\t","You win!")
        print("")

    playAgain() # restarts main() if user wants to play again

main()