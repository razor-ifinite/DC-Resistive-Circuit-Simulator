# Linear solver

The linear solver is the maths engine of the simulator. Each component adds its equations to a matrix, and the solver finds the unknown node voltages and voltage source currents by solving A x = b. The simulator then turns these numbers into the final report.

The solver uses Gaussian elimination with partial pivoting. It works through the matrix one column at a time. In each column it finds the row with the largest absolute value, swaps that row into place, and subtracts multiples of it from the rows below. This leaves an upper triangular matrix, which is solved from the bottom row upwards by back-substitution.

One design decision was to always choose the largest pivot, not just the first non-zero one. Dividing by a very small number magnifies rounding errors, and dividing by zero is impossible. If even the largest pivot is below 1e-12, the system has no unique solution, so the solver throws a clear error instead of returning meaningless numbers.

One thing I learned is that a system can have a perfectly good answer and still fail without row swapping. For example, a matrix with zero in its top left corner cannot be eliminated until its rows are exchanged. The arguments are also passed by value, so the solver can change its own copies while the caller's matrix stays the same.
