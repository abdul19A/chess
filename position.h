#include "states.h"
#include "attributes.h"
// read 70 bytes -> write into 70 bytes
typedef std::map<Position, std::set<Position>> MoveMap;
class ChessPosition : public ChessState{
    // generates moves given a chess state
    MoveMap PossibleMoves;
    std::string playedMoveString;
    Position BlackKingPosition;
    Position WhiteKingPosition;
    bool toMoveIsChecked;
    
    public:
    ChessPosition(std::string FEN): ChessState(FEN){
        PopulateMoves();
        applyAllFilters();
    }
    ChessPosition(const ChessState& state ): ChessState(state){
        PopulateMoves();
        applyAllFilters();
    }
    ChessPosition(const ChessPosition& other) : ChessState(other){
        this->PossibleMoves = other.PossibleMoves;
        this->BlackKingPosition = other.BlackKingPosition;
        this->WhiteKingPosition = other.WhiteKingPosition;
        this->toMoveIsChecked = other.toMoveIsChecked;
        this->playedMoveString = other.playedMoveString;
    }
    
    ChessPosition& operator=(const ChessPosition& other){
        if (this == &other) return *this;
        ChessState::operator=(other);
        this->PossibleMoves     = other.PossibleMoves;
        this->playedMoveString  = other.playedMoveString;
        this->BlackKingPosition = other.BlackKingPosition;
        this->WhiteKingPosition = other.WhiteKingPosition;
        this->toMoveIsChecked   = other.toMoveIsChecked;

        return *this;
    }
    void PopulateMoves(){
        PossibleMoves.clear();
        this->BlackKingPosition = INVALID_POS;
        this->WhiteKingPosition = INVALID_POS;
        this->toMoveIsChecked = false;
        this->playedMoveString = "";
        for (Position pos = 0; pos < 64; pos++){
            if (isValidPiece(getPiece(pos)))
                populatePieceMoves(pos);
        }
    }
    const std::set<Position>& getMoves(Position pos) const{
        return PossibleMoves.at(pos);
    }
    private:
    inline int getRelativeRow(Position from) const{
        // returns the row relative to the piece depending on the color
        if (isWhitePiece(from)){
            return 7 - getRow(from);
        }
        return getRow(from);
    }
    inline int getRelativeDy(Position from) const{
        if (isWhitePiece(from)){
            return -1;
        }
        return 1;
    }
    inline void addIfEmpty(Position from, Position to){
        if (to != INVALID_POS && getPiece(to) == ' ') PossibleMoves[from].emplace(to);
    }
    inline void addIfOpposite(Position from, Position to){
        if (to != INVALID_POS && isOppositeColor(getPiece(from), getPiece(to))) PossibleMoves[from].emplace(to);
    }
    inline void addIfOppositeOrEmpty(Position from, Position to){
        if (to != INVALID_POS && (getPiece(to) == ' ' || isOppositeColor(getPiece(from), getPiece(to)))) PossibleMoves[from].emplace(to);
    }
    inline void addThroughLine(Position from, int dx, int dy){
        Piece fromPiece = getPiece(from);
        Piece toPiece;
        Position curSquare;
        for (int i = 1; i < 8; i++){
            curSquare = movePosition(from, dx*i, dy*i);
            toPiece = getPiece(curSquare);
            if (!isValidPosition(curSquare) || isSameColor(fromPiece, toPiece)) return;
            PossibleMoves[from].emplace(curSquare); // its empty or black so add it
            if(isOppositeColor(fromPiece, toPiece)){
                return; // cant go further than what is taken
            }
        }
    }
    
    void populatePawnMoves(Position pawnPos){
        // enpassant and promotion not yet implemented
        int relRow = getRelativeRow(pawnPos);
        int dy =  getRelativeDy(pawnPos); 
        int dx = 1;
        int row = getRow(pawnPos), col = getCol(pawnPos);

        if      (relRow == 1 // double-forward
                 && isEmptySpot(movePosition(pawnPos, 0, dy))){ // next piece must be open
            addIfEmpty(pawnPos, movePosition(pawnPos, 0, dy+dy)); // add if 2 forward is open
        }
        else if (relRow == 4 // enpassant
                 && isValidPosition(getEnpassantPosition())
                 && (getRow(getEnpassantPosition()) - row == dy)   // must be 1 forward
                 && (abs(getCol(getEnpassantPosition())- col) == 1)   // must be one to the size
                ){ // must be 1 left or 1 right
            PossibleMoves[pawnPos].emplace(getEnpassantPosition());
        }
        addIfEmpty   (pawnPos, movePosition(pawnPos,   0, dy)); 
        addIfOpposite(pawnPos, movePosition(pawnPos,  dx, dy)); 
        addIfOpposite(pawnPos, movePosition(pawnPos, -dx, dy)); 
    }
    void populateRookMoves  (Position rookPos){
        for (int i = -1; i <= 1; i+=2){
            addThroughLine(rookPos, i, 0);
            addThroughLine(rookPos, 0, i);
        }
    }
    void populateBishopMoves(Position bishopPos){
        for (int i = -1; i <= 1; i+=2){
            for (int j = -1; j <= 1; j+=2){
                addThroughLine(bishopPos, i, j);
            }
        }
    }
    void populateQueenMoves (Position queenPos){
        Moves res;
        for (int i = -1; i <= 1; i++){
            for (int j = -1; j <= 1; j++){
                if (i == 0 && j == 0) continue;
                addThroughLine(queenPos, i, j);
            }
        }
    }
    void populateKingMoves  (Position kingPos){
        for (int i = -1; i <= 1; i++){
            for (int j = -1; j <= 1; j++){
                if (i == 0 && j == 0) continue;
                addIfOppositeOrEmpty(kingPos, movePosition(kingPos, i, j));
            }
        }
        bool isWhite = isWhitePiece(kingPos);
        if (canCastleKingside(isWhite) 
         && isEmptySpot(movePosition(kingPos, 1, 0))){
            addIfEmpty(kingPos, movePosition(kingPos, 2, 0));
        }
        if (canCastleQueenside(isWhite)
              && isEmptySpot(movePosition(kingPos, -1, 0))
              && isEmptySpot(movePosition(kingPos, -3, 0))){
            addIfEmpty(kingPos, movePosition(kingPos, -2, 0));
        }
        if (isWhite) this->WhiteKingPosition = kingPos;
        else this->BlackKingPosition = kingPos;
    }
    void populateKnightMoves(Position knightPos){
        for (int i = -1; i <= 1; i+=2){
            for (int j = -1; j <= 1; j+=2){
                addIfOppositeOrEmpty(knightPos, movePosition(knightPos, i*2, j));
                addIfOppositeOrEmpty(knightPos, movePosition(knightPos, i, j*2));
            }
        }
    }
    void populatePieceMoves (Position pos){
        switch (getUncoloredPiece(getPiece(pos))){
            case ' ':  return;
            case 'p':  return populatePawnMoves  (pos);
            case 'n':  return populateKnightMoves(pos);
            case 'b':  return populateBishopMoves(pos);
            case 'r':  return populateRookMoves  (pos);
            case 'q':  return populateQueenMoves (pos);
            case 'k':  return populateKingMoves  (pos);
            default: throw std::runtime_error("Invalid Piece");
        }
    }
    
    bool isPieceBeingAttacked(Position piece) const {
        bool pieceColor = isWhitePiece(piece);
        for (const auto& movePair: this->PossibleMoves){
            if (isWhitePiece(movePair.first) == pieceColor) continue;
            else if (movePair.second.find(piece) != movePair.second.end()) return true;
        }
        return false;
    }
    bool isInCheck(bool isWhite) const{
        return isPieceBeingAttacked(isWhite? this->WhiteKingPosition:this->BlackKingPosition);
    }
    
    void filterInvalidCastling(){
        Position kingPos = isWhiteToMove()? this->WhiteKingPosition: this->BlackKingPosition;
        int relRow = getRelativeRow(kingPos);
        std::set<Position>& moves = this->PossibleMoves[kingPos];
        // check kingside
        for (int i = -1; i <= 1; i+=2){
            Position adjacentMove = movePosition(kingPos, 1*i, 0);
            Position castlingMove = movePosition(kingPos, 2*i, 0);
            if (moves.find(castlingMove) == moves.end()) continue; // no castling so skip
            else if ( (moves.find(adjacentMove) == moves.end()) // in between covered
                   || (this->toMoveIsChecked) // cant castle if checked
            ) moves.erase(castlingMove); 
            
        }
        // if adjacent move is filtered out, filter out castling too
    }
    void filterInvalidMoves(){
        std::map<Position, std::set<Position>> toRemove;
        std::vector<Position> toRemovePiece;
        bool color = isWhiteToMove();
        // castling into check is automatically filtered
        // however cannot castle when inbetween position is being attacked
        for (const auto& movePair: this->PossibleMoves){
            if (isWhitePiece(movePair.first) != color){ 
                // cannot move this piece as it is not the correct color
                toRemovePiece.push_back(movePair.first);
                continue;
            }
            for (Position moveTo: movePair.second){
                if (getNextPosition(movePair.first, moveTo, Promotion::none).isInCheck(color)){ // if this move causes a check in the next turn
                    toRemove[movePair.first].emplace(moveTo);
                }
            }
        }
        for (Position p: toRemovePiece){ // remove all selected keys
            this->PossibleMoves.erase(p);
        }
        for (const auto& movePair: toRemove){
            for (Position move: movePair.second){
                this->PossibleMoves[movePair.first].erase(move);
            }
        }
    }
    void filterEmptyMoves(){
        std::set<Position> toRemove;
        for (const auto& movePair: this->PossibleMoves){ 
            if (movePair.second.size() == 0) toRemove.emplace(movePair.first);
        }
        for (const auto& move: toRemove){
            this->PossibleMoves.erase(move);
        }

    }
    void applyAllFilters(){
        filterInvalidMoves();
        filterInvalidCastling();
        filterEmptyMoves();
    }
    
    std::string describeMove(Position from, Position to){
        std::ostringstream oss;
        Piece piece = getPiece(from);
        Piece pieceUncolored = getUncoloredPiece(piece);
        // pawn -> just list position 
        int colFrom = getCol(from);
        int rowFrom = getRow(from);
        int colTo = getCol(to);
        if (pieceUncolored == 'p'){
            if (colFrom - colTo != 0){
                oss << getFile(colFrom) << 'x';
            }
        }
        else if (pieceUncolored == 'k'){
            if (colTo-colFrom == -2){
                // queenside castle;
                return "O-O-O";
            }
            else if (colTo-colFrom == 2){
                return "O-O";
            }
            else {
                oss << "K";
                if (getPiece(to) != ' ') {
                    oss << "x";
                }
            }
        }
        else {
            oss << uncoloredToWhite(pieceUncolored); // conversion to upper
            // add disambiguity here (kings and pawns cannot be ambiguos)
            bool isAmbiguosRank = false;
            bool isAmbiguosFile = false;
            bool isAmbiguosMove = false;

            for (const auto& otherMoves: this->PossibleMoves){
                if (getPiece(otherMoves.first) != piece || otherMoves.first == from){
                    continue;
                } 
                if (getPiece(otherMoves.first) == piece  // same piece
                    && otherMoves.second.find(to) != otherMoves.second.end()) // same ending move
                    {
                    // this move is ambiguos!
                    isAmbiguosMove = true;
                    if (getRow(otherMoves.first) == rowFrom){ // ambiguos rank
                        isAmbiguosRank= true;
                    }
                    else if (getCol(otherMoves.first) == colFrom){ // ambiguos file
                        isAmbiguosFile = true;
                    }

                }
            }
            if (isAmbiguosMove){
                if (!isAmbiguosFile) // if the file is not ambiguos display it
                    oss << getFile(colFrom);
                else if (!isAmbiguosRank) // the file is ambiguos but not the rank
                    oss << getRank(rowFrom);
                else // both the file and rank are ambiguos
                    oss << getFile(colFrom) << getCol(colFrom);   
            }


            //
            if (getPiece(to) != ' ') {
                oss << "x";
            }
        }
        
        oss << getChessPosition(to);

        return oss.str();
    }
    std::string describeMoveEffects(Position from, Position to, Promotion::choice choice){
        std::string effectStr;
        if (choice != Promotion::none){
            effectStr += '=';
            effectStr += uncoloredToWhite(Promotion::order[choice-1]);
        }
        if (this->toMoveIsChecked){
            if (isGameOver()) effectStr += '#';
            else effectStr += '+';
        }
        return effectStr;
    }
    std::set<Position> findPiece(Piece p){
        std::set<Position> positions;
        for (auto& moves: PossibleMoves){
            if (getPiece(moves.first) == p){
                positions.emplace(moves.first);
            }
        }
        return positions;
    }
    Position searchForMoveFrom(Piece p, Position to, char file_hint = 0, char rank_hint = 0){
        std::set<Position> similiarPieces = findPiece(isWhiteToMove()? p: getUncoloredPiece(p));
        std::vector<Position> foundMoves;
        for (Position pos: similiarPieces){
            const auto& moves = PossibleMoves.at(pos);
            if (moves.find(to) != moves.end()){
                foundMoves.push_back(pos);
            }
        }
        switch (foundMoves.size()){
        case 0: throw std::runtime_error("No move found");
        case 1: return foundMoves.at(0);
        default:
            Position foundPosition;
            bool isFound = false;
            for (Position pos: foundMoves){
                if ((!file_hint || getFile(getCol(pos)) == file_hint) &&
                    (!rank_hint || getRank(getRow(pos)) == rank_hint) ){
                    if (isFound) throw std::runtime_error("Argument hints are too ambiguos");
                    isFound = true;
                    foundPosition = pos;
                }
            }
            if (isFound){
                return foundPosition;
            }
            else {
                throw std::runtime_error("Argument hints are too restrictive");
            }
        }
    }

    public:
    std::set<MovePackage> getAllPossibleNextMoves() const{
        std::set<MovePackage> result;
        
        for (const auto& mv: PossibleMoves){
            Position from = mv.first;
            if (isPromotingPiece(from)){ // is a pawn ready to promote (if one move exists, all its moves result in promotion)
                for (Position to: mv.second){
                    result.emplace(MovePackage(from, to, Promotion::queen));
                    result.emplace(MovePackage(from, to, Promotion::rook));
                    result.emplace(MovePackage(from, to, Promotion::knight));
                    result.emplace(MovePackage(from, to, Promotion::bishop));
                }
            }
            else {
                for (Position to: mv.second){
                    result.emplace(MovePackage(from, to));
                }
            }
        }
        return result;
    }
    ChessPosition getNextPosition(Position from, Position to, Promotion::choice choice) const{
        ChessPosition nextPosition(*this);
        Piece pieceFrom = getPiece(from);
        Piece pieceTo = getPiece(to);
        Piece pieceType = getUncoloredPiece(pieceFrom);
        Position rowFrom = getRow(from);
        Position colFrom = getCol(from);
        Position rowTo = getRow(to);
        Position colTo = getCol(to);
        Position relRowFrom = getRelativeRow(from);
        Position relRowTo = getRelativeRow(to);

        bool pieceIsWhite = isWhiteColor(pieceFrom);
        bool addNewEnpassantPosition = false;
        int dy = getRelativeDy(from);
        bool playedPawnMove = false;

        // start playing move
        if (pieceType == 'p'){
            if (to == getEnpassantPosition()){ // take enpassant
                nextPosition.killPiece(movePosition(to, 0, pieceIsWhite? 1: -1)); // the only usage of deleting a piece
            }
            else if (rowTo-rowFrom == dy+dy){ // double move
                addNewEnpassantPosition = true;
            }
            else if (relRowFrom == 6 && choice != Promotion::none){ // promotion move, also let the filter skip over this
                nextPosition.PromotePiece(from, to, choice);
            }
            playedPawnMove = true;   
        }

        if (pieceType == 'k'){ // any king move results in castling being disabled
            // move rooks 
            if (colTo-colFrom == 2 && nextPosition.canCastleKingside(pieceIsWhite)){
                nextPosition.MovePieceRaw(getPosition(7, rowFrom), getPosition(5, rowFrom));
            }
            else if (colTo-colFrom == -2 && nextPosition.canCastleQueenside(pieceIsWhite)){
                nextPosition.MovePieceRaw(getPosition(0, rowFrom), getPosition(3, rowFrom));
            }
            nextPosition.disableQueensideCastle(pieceIsWhite);
            nextPosition.disableKingsideCastle(pieceIsWhite);
            
        }
        else if (pieceType == 'r'){ // any rook move disables castling for its side
            if (colFrom == 7 && relRowFrom == 0){
                nextPosition.disableKingsideCastle(pieceIsWhite);
            }
            else if (colFrom == 1 && relRowFrom == 0) {
                nextPosition.disableQueensideCastle(pieceIsWhite);
            }
        }
        if (pieceTo != ' '){
            // taking a piece

            // taking a rook results in disabling castling
            if (getUncoloredPiece(pieceTo) == 'r' 
             && nextPosition.canCastleKingside(!pieceIsWhite)
             && relRowTo == 0 && colTo == 7){
            nextPosition.disableKingsideCastle(!pieceIsWhite);
            }
            else if (getUncoloredPiece(pieceTo) == 'r' 
             && nextPosition.canCastleQueenside(!pieceIsWhite)
             && relRowTo == 0 && colTo == 0){
            nextPosition.disableQueensideCastle(!pieceIsWhite);
            }
            
        }
        // reset after each move as you can only enpassant as soon as you get the opportunity
        nextPosition.clearEnpassantPosition();

        // update enpassant possition
        if (addNewEnpassantPosition)
            nextPosition.setEnpassantPosition(movePosition(from, 0, dy));

        // 50 move rule
        if (nextPosition.getPiece(to) != ' ' || playedPawnMove){
            nextPosition.resetFiftyMoveRule();
        }
        else {
            nextPosition.incrementFiftyMoveRule();
        }

         // we already moved the promoted pawn, but if this is not a promotion, make sure to move it 
        if (choice == Promotion::none)
            nextPosition.MovePieceRaw(from, to);
        
        // update the next position
        nextPosition.incrementHalfMove();
        nextPosition.PopulateMoves();
        return nextPosition;
    }
    MovePackage decodeChessMove(std::string_view chessMove){
        char first = chessMove[0];
        char last = chessMove[chessMove.size()-1];
        Position from;

        // remove the move effects at the end
        if (last == '#' || last == '+'){
            chessMove = chessMove.substr(0, chessMove.size()-1);
        }
        // castling
        if (chessMove == "O-O-O"){
            from = isWhiteToMove()? this->WhiteKingPosition : this->BlackKingPosition;
            return {from, movePosition(from, -2, 0), Promotion::none};
        }
        else if (chessMove == "O-O"){
            from = isWhiteToMove()? this->WhiteKingPosition : this->BlackKingPosition;
            return {from, movePosition(from, 2, 0), Promotion::none};
        }

        // piece moves
        if (first >= 'A' && first <= 'Z'){
            // get the move from the last2 characters
            std::string last2(chessMove.substr(chessMove.size() - 2));
            chessMove = chessMove.substr(0, chessMove.size()-2);
            if (chessMove.at(chessMove.size()-1) == 'x'){
                chessMove = chessMove.substr(0, chessMove.size()-1);
            }
            Position to = getIndexPosition(last2);

            Piece piece = chessMove[0];
            char file_hint = 0;
            char rank_hint = 0;
            
            if (chessMove.size() == 2){
                if (isValidFile(chessMove[1])){
                    file_hint = chessMove[1];
                }
                else if (isValidRank(chessMove[1])){
                    rank_hint = chessMove[1];
                }
                else throw std::runtime_error("Invalid character found");
            }
            else if (chessMove.size() == 3){
                file_hint = chessMove[1];
                rank_hint = chessMove[2];
            }
            else if (chessMove.size() != 1) throw std::runtime_error("Invalid str size");

            from = searchForMoveFrom(piece, to, file_hint, rank_hint);
            return {from, to, Promotion::none};
        }
        else { // pawn moves
            Promotion::choice choice = Promotion::none;

            if (chessMove.at(chessMove.size() - 2) == '='){
                choice = getPromotionChoice(chessMove[chessMove.size() - 1]);
                chessMove = chessMove.substr(0, chessMove.size()-2);   
            }

            std::string last2(chessMove.substr(chessMove.size() - 2));
            chessMove = chessMove.substr(0, chessMove.size()-2);

            if (chessMove.size() > 0 && chessMove.at(chessMove.size()-1) == 'x'){ // ignore these
                chessMove = chessMove.substr(0, chessMove.size()-1);
            }
             
            Position to = getIndexPosition(last2);
            from = searchForMoveFrom('P', to, chessMove[0]);
            return {from, to, choice};
        }
    }
    bool isMovingPiece(Position piece) const{
        if (PossibleMoves.find(piece) == PossibleMoves.end()) return false;
        else return true;
    }
    bool getIsInCheck() const{
        return this->toMoveIsChecked;
    }
    Position getKingPosition() const{
        return isWhiteToMove()? this->WhiteKingPosition: this->BlackKingPosition; 
    }
    std::string MovesToStr(Position pos) const{
        if (PossibleMoves.find(pos) == PossibleMoves.end()) return "[]"; 
        std::ostringstream oss;
        oss << "{";
        int i = 0;
        for (Position p: PossibleMoves.at(pos)){
            if (i++ > 0) oss << ", ";
            oss << getChessPosition(p);
        }
        oss << "}";
        return oss.str();
    }
    void print(Position pos) const{
        std::cout
        << "piece        :" << "("<< (isValidPosition(pos)? getPiece(pos):'?') <<")"<<'\n'
        << "moves        :" << MovesToStr(pos) << '\n'
    //    << "isvalidpiece :" << (isValidPiece(getPiece(pos)) ? "True": "False") << '\n' 
    //    << "getrow       :" << (int)getRow(pos) << '\n'
    //    << "getcol       :" << (int)getCol(pos) << '\n' 
        << "getchesspos  :" << getChessPosition(pos) << '\n' 
    //    << "blackKingPos :" << getChessPosition(this->BlackKingPosition) << '\n' 
    //    << "whiteKingPos :" << getChessPosition(this->WhiteKingPosition) << '\n' 
    //    << "isvalidpos   :" << (isValidPosition(pos) ? "True": "False") << '\n'
        << "isCheck      :" << (getIsInCheck() ? "True": "False") << '\n'
        << "isGameOver   :" << (isGameOver() ? "True": "False") << '\n'
        << "enpassant    :" << getChessPosition(getEnpassantPosition()) << '\n'
        << "toMove       :" << (isWhiteToMove() ? "White": "Black") << '\n'
        << "lastMove     :" << getLastMoveString() << '\n'
        << "gameScore    :" << calculatePieceAdvantage() << '\n'
        << "castling     : "<< (canCastleQueenside(isWhiteToMove())?'Q':'x') << ", " << (canCastleKingside(isWhiteToMove())?'K':'X') << '\n'
        ;
    }
    bool isValidMove(Position from, Position to) const{
        return ((PossibleMoves.find(from)     != PossibleMoves.end()) &&
                (PossibleMoves.at(from).find(to) != PossibleMoves.at(from).end()));
    }
    bool isPromotingPiece(Position pos) const{
        return getUncoloredPiece(getPiece(pos)) == 'p' && getRelativeRow(pos) == 6;
    }
    Promotion::choice getPromotion(Position selectedSquare, Position to){
        if (getCol(selectedSquare) != getCol(to)) return Promotion::none;
        
        int row = getRow(selectedSquare);
        if (isWhiteToMove()){
            row = 7 - row;
        }
        if (row < 4 || row > 7) return Promotion::none;
        int dy = 7 - row;
        return (Promotion::choice)(dy + 1); // quicker
        // 7 -> queen, 6 -> knight, 5 -> rook, 4->bishop
    }
    std::string getLastMoveString() const{
        return this->playedMoveString;
    }
    bool isGameOver() const{
        return (getFiftyMoveRuleCounter() >= 50 || this->PossibleMoves.size() == 0);
    }
           void update(Position from, Position to, Promotion::choice possiblePromotion = Promotion::none){
        std::string moveStr = describeMove(from, to);  
        *this = getNextPosition(from, to, possiblePromotion);
        this->toMoveIsChecked = isInCheck(isWhiteToMove());
        applyAllFilters();
        std::string effectsStr = describeMoveEffects(from, to, possiblePromotion);
        this->playedMoveString = moveStr + effectsStr;
    }
    inline void update(MovePackage mvpkg){
        update(mvpkg.from, mvpkg.to, mvpkg.promotionChoice);
    }
};