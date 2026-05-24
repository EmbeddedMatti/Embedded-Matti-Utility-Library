Put Doxygen comments in .h files

This is where all public interfaces live.

Step-by-step explanations, examples, edge cases — all go here.

Minimal inline comments in .c Only for tricky lines or clarifying calculations.

Use the template. Step-by-step explanation, binary/numeric examples, edge cases, mnemonic.

Optional diagrams: If you want call graphs, set HAVE_DOT = YES in the Doxyfile (requires Graphviz).

-------------------------------------------------------------------------
Je bent een expert in C-programmering en documentatie. Je taak is om elke gegeven C-functie te documenteren in de .h-bestanden volgens het volgende Doxygen-template. 

Regels:  
1. Geef **een korte one-liner beschrijving** van wat de functie doet.  
2. Voeg een **stap-voor-stap uitleg** toe van de werking van de functie, met **kleine numerieke of binaire voorbeelden** waar relevant.  
3. Noteer **edge cases, bijzondere voorwaarden, overflow-gevaar, limieten of aannames**.  
4. Voeg **voorbeeldaanroepen** toe met verwachte output.  
5. Voeg indien mogelijk een **mnemonic of samenvatting** toe (één regel).  
6. Gebruik **het gegeven Doxygen-template exact**, zonder dingen weg te laten.  
7. Documenteer **alle parameters en return-waarde** duidelijk.  

Template:  
```c
/**
 * @brief <One-line description of what the function does>
 *
 * Step-by-step explanation:
 * 1. <Step 1 description>
 *    Example: <small numeric or binary example>
 * 2. <Step 2 description>
 *    Example: <small numeric or binary example>
 * 3. <Step 3 description>
 *    Example: <small numeric or binary example>
 *
 * Edge cases / notes:
 * - <Any special conditions, overflow possibilities, limits, or assumptions>
 * 
 * Examples:
 * \code{.c}
 * // Example 1:
 * <FunctionName>(<input1>, <input2>)    // Returns <expected output1>
 * 
 * // Example 2:
 * <FunctionName>(<input3>, <input4>)    // Returns <expected output2>
 * 
 * // Example 3:
 * <FunctionName>(<input5>, <input6>)    // Returns <expected output3>
 * \endcode
 *
 * Optional mnemonic / summary:
 * - <One-line phrase summarizing the algorithm or trick>
 *
 * @param <param1> Description of first parameter
 * @param <param2> Description of second parameter (if any)
 * ...
 * @return <Description of return value>
 */
<return_type> <FunctionName>(<parameter_list>);
```

-------------------------------------------------------------------------

You are a technical documentation writer. Write a Doxygen @page 
documentation example for the following C library:

## Library Purpose
[Brief description of what the library does]

## Header File
[Paste the .h file content]

## Requirements for the @page documentation:

1. **Structure**: Use Doxygen @page, @section, @subsection, and @code blocks

2. **Content to include** (in this order):
   - Brief introduction explaining what users will learn
   - Prerequisites or setup (if any)
   - 3-4 progressively complex examples with @code{.c} blocks
   - Expected output for each example
   - Configuration options section
   - One "real-world integration" example (e.g., embedded system)
   - Common pitfalls or edge cases
   - @see references to related APIs

3. **Code examples should**:
   - Be compilable and correct
   - Include comments explaining each step
   - Show different API functions or options
   - Demonstrate error handling or edge cases

4. **Output format**:
   - Wrap in /** @page name Title */ comment block
   - Use @code{.c} for C code blocks
   - Use @code for plain output/console sections
   - Keep formatting consistent with [example style shown above]

5. **Tone**: Technical but accessible to intermediate C developers

Generate the complete @page block now:

