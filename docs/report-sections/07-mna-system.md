### MnaSystem

MnaSystem builds the equations that describe the circuit. Components never edit the matrix themselves. Each one describes itself through the MnaStamper interface, for example "a conductance between nodes 1 and 2", and MnaSystem writes the numbers into the correct cells of the matrix A and the right-hand side b. This keeps the components independent of how the matrix is laid out.

The method is Modified Nodal Analysis. Every node except ground has one row and one column, representing its unknown voltage. Each voltage source adds one extra row and column, because its current is also unknown and its two nodes must differ by the source voltage. Ground is left out because it is defined as 0 V.

A resistor adds its conductance to the diagonal entries of its two nodes and subtracts it from the entries linking them, so each node's row states Kirchhoff's current law. A current source only changes the right-hand side.

One design choice was to check all node numbers before writing anything, so an invalid call cannot leave the system half changed. A single small helper converts node numbers to row numbers and skips ground, which avoids repeating that arithmetic.
