
Put Doxygen comments in .h files

This is where all public interfaces live.

Step-by-step explanations, examples, edge cases — all go here.

Minimal inline comments in .c Only for tricky lines or clarifying calculations.

Use the template. Step-by-step explanation, binary/numeric examples, edge cases, mnemonic.

Optional diagrams: If you want call graphs, set HAVE_DOT = YES in the Doxyfile (requires Graphviz).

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
 *    Example: ...
 * ...
 *
 * Edge cases / notes:
 * - <Any special conditions, overflow possibilities, limits, or assumptions>
 *
 * Examples:
 * <FunctionName>(<input1>, ...) -> <expected output>
 * <FunctionName>(<input2>, ...) -> <expected output>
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
 *    Example: ...
 *
 * Edge cases / notes:
 * - <Any special conditions, overflow possibilities, limits, or assumptions>
 *
 * Examples:
 * <FunctionName>(<input1>, ...) -> <expected output>
 * <FunctionName>(<input2>, ...) -> <expected output>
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