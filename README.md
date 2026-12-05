
#mini-3d-engine-in-C

A simple 3D engine for C, using basic graphics. (This project is for my EPQ for school :3)

I've written code for OpenGL before, especially matrix functions, but I wanted to take a more professional approach when implementing matrix structs. Previously, I used nested arrays (like Python), which worked, but it's not as efficient or flexible as this new approach.

I was in school thinking about my EPQ project, specifically about how this is the third time I'm writing this 3D "engine". I thought it was funny until an idea popped into my head. Now, you see, I love to follow in the C devs' footsteps. My idea was based on C syntax, like how an int can be interpreted as an address/hex, float, or even a character. I loved the idea of interpreting data in multiple ways, so I decided to do exactly that.

I made my matrix struct with that in mind. The row and col variables tell functions how the matrix is to be interpreted. There is a fixed 1D array that holds enough elements for a maximum 4x4 matrix; if you need smaller matrix dimensions, you can simply set row or col to your liking.

I like this approach very much because:

1. I don't have to make separate vector structs and separate vector_matrix_product and matrix_product functions.
2. I avoid the complex overhead of a 2D array and the precautions that come with it, plus it has simpler memory management.
3. It's cache-friendly since it's just a contiguous memory block!
4. It's flexible! A big matrix can be interpreted as a smaller matrix, or you can easily expand it with no realloc needed (max 4x4).
   
For an n × n matrix, I'd have to create another struct (probably best to name it MATRIX_DYNAMIC) since it will use flexible arrays so you can malloc your matrix of choice, and I'd have to do something about the matrix functions since they currently only accept the MATRIX struct (the normal matrix struct).

A few of the limitations are that:
1. You could theoretically create a matrix with a valid array but set it to have row = -67, col = -1 (or forget to initialise them), which would cause automatic rejection by most helper functions.
2. It's a bit harder to implement multiplication compared to a 2D array (or simply making fixed matrix multiplication like matrixXmatrix() where it only accepts 4x4 matrices) (from my experience).
3. The matrix indices are not as clear as they would be in a 2D array (e.g., m2d[0][1] == m1d[1] == row = 1, column = 2).
