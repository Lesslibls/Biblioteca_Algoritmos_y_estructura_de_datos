<h1> Sistema de Gestión para Biblioteca Pública </h1>

<hr>
<br>
<p>
Este es un proyecto de software para la gestión de una biblioteca, desarrollado en C++. El programa utiliza diversas estructuras de datos y algoritmos para organizar y automatizar las operaciones diarias de la biblioteca.</p>
<br>
<h2>Funcionalidades Principales</h2>

Atención al Cliente: Gestiona turnos para los usuarios que esperan servicio.

Inventario Principal: Administra el inventario de libros con un sistema de prioridad y búsqueda por estante.

Área Infantil: Permite gestionar, buscar y eliminar libros específicos de la sección infantil.

Libros Devueltos: Lleva un registro de los libros que han sido devueltos, listos para ser reubicados.

Administración de Sucursales: Mantiene una lista de las diferentes sucursales de la biblioteca, permitiendo agregar, buscar y eliminar ubicaciones.

Estructuras de Datos y Algoritmos
El proyecto está construido sobre los siguientes conceptos clave de la programación:

Colas (Queues): Utilizadas para la atención al cliente (FIFO) y el inventario principal.

Árboles Binarios de Búsqueda (Binary Search Trees): Usados para la gestión del área infantil, permitiendo una búsqueda binaria eficiente.

Pilas (Stacks): Implementadas para la gestión de libros devueltos, siguiendo una lógica LIFO (último en entrar, primero en salir).

Grafos (Graphs): Representados por la clase GrafoSucursales, que gestiona las ubicaciones de la biblioteca.

Algoritmos de Ordenamiento y Búsqueda: Incluye la implementación de Quicksort para ordenar los libros del área infantil y búsqueda secuencial para encontrar libros por nombre.