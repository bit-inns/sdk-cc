## The Terminal User Interface Module

For developers to develop a terminal application. 

### Reading

To understand the module, read in the following sequence:

1. `utils/`: color, and string etc. utilities
2. domain: 
   - `canvas.h`: include cell, and screen obj, which renderer will use to paint on terminal
   - `style.h` and `layout.h` are used by dom node to decide how dom node will paint on canvas objs
   - `event.h`: supported events
3. `components/`: concrete implementation of components, like input, button, text area, etc.
4. `dom/`: the dom model, these are implementations of the dom elements that determine how they will be painted
5. singleton:
   - `parser.h`: receive input and translate them into events
   - `dispatcher.h`: receive parser-passed event and dispatch them to component instances
   - `renderer.h`: use root node to render the canvas objects
   - `app.h`: orchestrate
6. misc:
   - `macro.h`: global constants

### Usage

To be written.