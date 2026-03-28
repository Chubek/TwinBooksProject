% docs/doxygen.cls
% A custom LaTeX class for Doxygen-generated PDF documentation.
% Author: Gemini
% Date: 2026/03/28

% --- Class Identification ---
\NeedsTeXFormat{LaTeX2e}
\ProvidesClass{doxygen}[2026/03/28 v1.0 Doxygen PDF Style]

% --- Process Options ---
% Pass any unknown options (like 10pt, 11pt, a4paper, etc.) to the base 'book' class.
\DeclareOption*{\PassOptionsToClass{\CurrentOption}{book}}
\ProcessOptions\relax

% --- Load Base Class and Core Packages ---
\LoadClassWithOptions{book}

\RequirePackage[utf8]{inputenc}
\RequirePackage[T1]{fontenc}
\RequirePackage{graphicx}
\RequirePackage{amsmath, amssymb}
\RequirePackage[a4paper, margin=1in, headheight=13.6pt]{geometry} % Set page margins
\RequirePackage{xcolor}          % For custom colors
\RequirePackage{hyperref}        % For clickable links
\RequirePackage{fancyhdr}        % For custom headers and footers
\RequirePackage{titlesec}        % For custom section/chapter titles
\RequirePackage{tocbibind}       % Add TOC/bibliography to the TOC
\RequirePackage{listings}        % For styling source code
\RequirePackage{sourcecodepro}   % A great monospaced font for code

% --- Define Project Colors ---
\definecolor{DenseBlue}{HTML}{005bb5} % A strong blue for headings
\definecolor{DenseGrey}{HTML}{4f4f4f} % A dark grey for text
\definecolor{CodeBg}{HTML}{f5f5f5}    % A light background for code blocks

% --- Typography Settings ---
\renewcommand{\familydefault}{\sfdefault} % Use a sans-serif font for a modern look
\setmainfont{TeX Gyre Heros} % A high-quality Helvetica clone. Change if you prefer.
\color{DenseGrey}

% --- Hyperlink Setup ---
\hypersetup{
    colorlinks=true,
    linkcolor=DenseBlue,
    citecolor=DenseBlue,
    filecolor=magenta,
    urlcolor=DenseBlue,
    pdftitle={\Doxytitle}, % Use Doxygen's variables
    pdfauthor={DENSE Project},
    pdfsubject={\DoxyProjectBrief},
    bookmarksopen=true,
    bookmarksnumbered=true
}

% --- Chapter and Section Styling (using titlesec) ---
\titleformat{\chapter}[display]
  {\normalfont\huge\bfseries\color{DenseBlue}}
  {\chaptertitlename\ \thechapter}{20pt}{\Huge}
\titlespacing*{\chapter}{0pt}{-30pt}{40pt}

\titleformat{\section}
  {\normalfont\Large\bfseries\color{DenseBlue}}
  {\thesection}{1em}{}

\titleformat{\subsection}
  {\normalfont\large\bfseries}
  {\thesubsection}{1em}{}

% --- Header and Footer Styling (using fancyhdr) ---
\pagestyle{fancy}
\fancyhf{} % Clear all header and footer fields
\fancyhead[L]{\Doxyprojectname}
\fancyhead[R]{\leftmark} % \leftmark gives the current chapter name
\fancyfoot[C]{\thepage}
\renewcommand{\headrulewidth}{0.4pt}
\renewcommand{\footrulewidth}{0pt}
\fancypagestyle{plain}{%
  \fancyhf{}%
  \fancyfoot[C]{\thepage}%
  \renewcommand{\headrulewidth}{0pt}%
  \renewcommand{\footrulewidth}{0pt}%
}

% --- Code Listing Styling (using listings) ---
\lstdefinestyle{customc}{
  backgroundcolor=\color{CodeBg},
  commentstyle=\color{green!50!black},
  keywordstyle=\color{blue},
  stringstyle=\color{purple},
  basicstyle=\footnotesize\ttfamily,
  breakatwhitespace=false,
  breaklines=true,
  captionpos=b,
  keepspaces=true,
  numbers=left,
  numbersep=5pt,
  showspaces=false,
  showstringspaces=false,
  showtabs=false,
  tabsize=2,
  frame=single,
  rulecolor=\color{black!20},
  xleftmargin=15pt,
  xrightmargin=15pt,
  framexleftmargin=15pt,
}
\lstset{style=customc}

% --- Redefine the \maketitle command for a Custom Title Page ---
\renewcommand{\maketitle}{%
  \begin{titlepage}
    \begin{flushleft} % Align content to the left
      \vspace*{2cm}
      {\Huge\bfseries\color{DenseBlue} \Doxytitle \par}
      \vspace{0.5cm}
      {\LARGE \DoxyProjectBrief \par}
      \vspace{1.5cm}
      \rule{\linewidth}{0.5pt}
      \par
      \vspace{1cm}
      {\Large\bfseries API \& Engine Documentation\par}
      \vspace{0.5cm}
      {\large Version: \DoxyProjectNumber \par}
      \vfill
      \par
      {\large Generated on: \\
      \textbf{2026/03/28} (Gregorian) \\
      \textbf{1405/01/08} (Jalali) \\
      \vspace{0.5cm}
      Powered by Doxygen \doxygenversion
      }
    \end{flushleft}
  \end{titlepage}
}

% --- Final Configurations ---
% Allow for better spacing and paragraphing
\setlength{\parindent}{0pt}
\setlength{\parskip}{1ex}
