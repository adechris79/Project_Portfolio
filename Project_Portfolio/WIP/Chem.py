import math
class Consts:
    Planck = 6.626e-34

class Subatom:

    class Electron:
        mass = 9.109e-31
        charge = -1.6022e-19

    class Proton:
        mass = 1.673e-27
        charge = 1.6022e-19

    class Neutron:
        mass = 1.675e-27
        charge = 0

    def __init__(self):
        self.velocity = 0
        self.r = 0
        # also need to associate with a parent atom

class Atom:
    obj_type = "Object" # can be Object, Environment

    def __init__(self, n, p, e): # ideal compromise would be to use an API to get element properties
                                # standalone version just takes basic subatom particle counts
        self.neutrons = n
        self.protons = p
        self.electrons = e
        # how and why to make these instances?
        # avg pixels zooming out

        # de Broglie 
        self.lam = Consts.Planck/Subatom.Electron.mass/Subatom.Electron.velocity
                                                                # that's why

        # initializing electrons
        self.orbitals = []
        if(e >= 2):
            self.orbitals.append([Subatom.Electron(), Subatom.Electron()])

            n = math.ceil((e - 2) / 8)

            for i in range(1, n):
                for j in range(8):
                    self.orbitals[i][j] = Subatom.Electron()

    # properties
    def philicity(self):
        if self.p > self.electrons:
            return "base"
        else:
            return "acid"
        
    def valence(self):
        orbital_c = self.electrons

        if orbital_c - 2 <= 0:
            return orbital_c
        
        orbital_c -= 2

        while orbital_c > 0:
            orbital_c -= 8

        return -orbital_c
    
