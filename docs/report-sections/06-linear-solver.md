\### Linear Solver



The linear solver serves as the mathematical core of the simulator. Every component contributes its equations to a matrix, and the solver calculates the unknown node voltages and voltage source currents by solving the equation Ax = b. These calculated values are then used by the simulator to generate the final results.



The method used by the solver is Gaussian elimination with partial pivoting. It processes the matrix column by column. For each column, it identifies the row containing the largest absolute value, moves that row into the correct position, and eliminates the values beneath it by subtracting suitable multiples of the selected row. This process produces an upper triangular matrix, which is then solved from the last row to the first using back-substitution.



An important design choice was to select the largest available pivot rather than simply using the first non-zero value. This is because dividing by a very small number can increase rounding errors, while division by zero is not possible. If the largest available pivot is still smaller than 1e-12, the system is considered unable to produce a unique solution. In such cases, the solver displays a clear error message instead of producing unreliable results.



One important lesson I learned is that a system may have a valid solution but still fail if row swapping is not performed. For instance, if the first element in the top-left corner of a matrix is zero, elimination cannot proceed properly until the rows are rearranged. Additionally, the solver receives its arguments by value, meaning it works on separate copies of the data without modifying the original matrix supplied by the caller.

