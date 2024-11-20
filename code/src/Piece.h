class Piece {
    public:
        Piece();
        virtual ~Piece();
        
        int32_t PieceID;
        int8_t PieceType;
        void evalState();
};